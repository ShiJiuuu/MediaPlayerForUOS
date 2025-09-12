# music_rec_revision_4.py（最终整合版本）
# ✅ 融合特征提取（Essentia+CNN）、AutoEncoder、KMeans、协同过滤、用户画像与内容推荐融合

import os
import json
import subprocess
from pathlib import Path
import pandas as pd
import numpy as np
import librosa
import torch
import torch.nn as nn
from sklearn.preprocessing import StandardScaler
from sklearn.cluster import KMeans
from sklearn.metrics.pairwise import cosine_similarity
from tensorflow.keras.models import Model # type: ignore
from tensorflow.keras.layers import Input, Dense # type: ignore

# -------------------------------
# AudioCNN 网络定义
# -------------------------------
class AudioCNN(nn.Module):
    def __init__(self):
        super(AudioCNN, self).__init__()
        self.encoder = nn.Sequential(
            nn.Conv2d(1, 32, kernel_size=3, padding=1),
            nn.BatchNorm2d(32), nn.ReLU(), nn.MaxPool2d(2),
            nn.Conv2d(32, 64, kernel_size=3, padding=1),
            nn.BatchNorm2d(64), nn.ReLU(), nn.MaxPool2d(2),
            nn.Conv2d(64, 128, kernel_size=3, padding=1),
            nn.ReLU(), nn.AdaptiveAvgPool2d((1, 1))
        )
        self.fc = nn.Linear(128, 128)

    def forward(self, x):
        x = self.encoder(x)
        x = x.view(x.size(0), -1)
        return self.fc(x)

# -------------------------------
# 特征提取模块（Essentia + CNN）
# -------------------------------
def extract_essentia(audio_path, output_dir="essentia_out"):
    os.makedirs(output_dir, exist_ok=True)
    json_path = os.path.join(output_dir, Path(audio_path).stem + ".json")
    cmd = f"streaming_extractor_music {audio_path} {json_path}"
    subprocess.run(cmd, shell=True, check=True)
    with open(json_path, 'r') as f:
        feat = json.load(f)
    hl = feat['highlevel']
    rh = feat['rhythm']
    return {
        'valence': hl['valence']['value'],
        'energy': hl['energy']['value'],
        'danceability': hl['danceability']['value'],
        'acousticness': hl['acousticness']['value'],
        'tempo': rh['bpm']
    }

def extract_cnn(audio_path, model):
    y, _ = librosa.load(audio_path, sr=44100, mono=True, duration=5.0)
    S = librosa.feature.melspectrogram(y=y, sr=44100, n_mels=128)
    S_dB = librosa.power_to_db(S, ref=np.max)
    S_norm = (S_dB - np.mean(S_dB)) / (np.std(S_dB) + 1e-6)
    if S_norm.shape[1] < 128:
        pad = 128 - S_norm.shape[1]
        S_norm = np.pad(S_norm, ((0, 0), (0, pad)), mode='constant')
    else:
        S_norm = S_norm[:, :128]
    input_tensor = torch.tensor(S_norm).unsqueeze(0).unsqueeze(0).float()
    with torch.no_grad():
        return model(input_tensor).squeeze(0).numpy()

def fuse_features(audio_list):
    cnn_model = AudioCNN()
    records = []
    for path in audio_list:
        tid = Path(path).stem
        try:
            ess = extract_essentia(path)
            cnn = extract_cnn(path, cnn_model)
        except Exception as e:
            print(f"Error with {path}: {e}")
            continue
        feat_all = [ess[k] for k in ['valence', 'energy', 'danceability', 'tempo', 'acousticness']] + list(cnn)
        record = {'track_id': tid}
        for i, val in enumerate(feat_all):
            record[f'feat_{i}'] = val
        records.append(record)
    df = pd.DataFrame(records)
    scaler = StandardScaler()
    feat_cols = [c for c in df.columns if c.startswith('feat_')]
    df[feat_cols] = scaler.fit_transform(df[feat_cols])
    return df

# -------------------------------
# AutoEncoder 构建模块
# -------------------------------
def build_autoencoder(input_dim, encoding_dim=8):
    input_layer = Input(shape=(input_dim,))
    encoded = Dense(64, activation='relu')(input_layer)
    encoded = Dense(encoding_dim, activation='relu')(encoded)
    decoded = Dense(64, activation='relu')(encoded)
    decoded = Dense(input_dim, activation='linear')(decoded)
    autoencoder = Model(input_layer, decoded)
    encoder = Model(input_layer, encoded)
    autoencoder.compile(optimizer='adam', loss='mse')
    return autoencoder, encoder

# -------------------------------
# 协同过滤推荐得分模块
# -------------------------------
def collaborative_filter_score(user_id, user_data, all_track_ids):
    rating_matrix = user_data.pivot_table(index='user_id', columns='track_id', values='rating').fillna(0)
    if user_id not in rating_matrix.index:
        return np.zeros(len(all_track_ids))
    user_vec = rating_matrix.loc[user_id].values
    sim_matrix = cosine_similarity([user_vec], rating_matrix.values)[0]
    pred_scores = np.dot(sim_matrix, rating_matrix.values) / (np.sum(sim_matrix) + 1e-6)
    score_map = dict(zip(rating_matrix.columns, pred_scores))
    return np.array([score_map.get(tid, 0.0) for tid in all_track_ids])

# -------------------------------
# 用户画像构建模块
# -------------------------------
def build_user_profile(user_id, user_data, full_df, embeddings):
    user_tracks = user_data[user_data['user_id'] == user_id]['track_id'].values
    user_vecs = embeddings[full_df['track_id'].isin(user_tracks)]
    if len(user_vecs) == 0:
        return None
    return np.mean(user_vecs, axis=0)

# -------------------------------
# 推荐模块（融合内容推荐 + 协同过滤）
# -------------------------------
def recommend(profile_vec, all_vecs, full_df, input_ids, user_id=None, user_data=None, top_k=10, alpha=0.6):
    content_sim = cosine_similarity([profile_vec], all_vecs)[0]
    if user_id and user_data is not None:
        cf_score = collaborative_filter_score(user_id, user_data, full_df['track_id'].values)
        final_score = alpha * content_sim + (1 - alpha) * cf_score
    else:
        final_score = content_sim
    full_df['score'] = final_score
    return full_df[~full_df['track_id'].isin(input_ids)].sort_values("score", ascending=False).head(top_k)

# -------------------------------
# 主推荐流程
# -------------------------------
def main():
    audio_files = ["夢一場.mp3", "Love Story.mp3", "Someone Like You.mp3"]
    new_df = fuse_features(audio_files)
    full_df = pd.read_csv("data.csv")
    user_data = pd.read_csv("user_data_v2.csv")

    df = pd.concat([full_df, new_df], ignore_index=True)
    feat_cols = [col for col in df.columns if col.startswith("feat_")]
    X = df[feat_cols].values

    kmeans = KMeans(n_clusters=10, random_state=42)
    df['cluster'] = kmeans.fit_predict(X)

    autoencoder, encoder = build_autoencoder(input_dim=X.shape[1])
    autoencoder.fit(X, X, epochs=30, batch_size=32, verbose=0)
    embeddings = encoder.predict(X)

    user_id = "U001"
    input_ids = [Path(f).stem for f in audio_files]
    profile = build_user_profile(user_id, user_data, df, embeddings)
    if profile is None:
        print("无有效用户画像，无法推荐")
        return

    top_recs = recommend(profile, embeddings, df, input_ids, user_id, user_data, top_k=10)
    print("推荐结果：")
    print(top_recs[['track_id', 'score']])

    print("\n用户画像向量：")
    print(profile)

if __name__ == '__main__':
    main()
