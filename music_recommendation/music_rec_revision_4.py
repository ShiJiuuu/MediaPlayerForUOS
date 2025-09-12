import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
from sklearn.preprocessing import StandardScaler, MinMaxScaler
from sklearn.cluster import KMeans
from sklearn.decomposition import PCA
from sklearn.metrics.pairwise import cosine_similarity
from sklearn.model_selection import train_test_split
from scipy.spatial.distance import cdist
from tensorflow.keras.models import Model # type: ignore
from tensorflow.keras.layers import Input, Dense # type: ignore
import essentia
from essentia.standard import MonoReader, RhythmExtractor2013

def extract_audio_features(audio_file):
    audio = MonoReader(filename=audio_file)
    audio_signal = audio()
    extractor = RhythmExtractor2013()
    rhythm, _, _, _, _ = extractor(audio_signal)
    features = {
        'danceability': rhythm['danceability'],
        'energy': rhythm['energy'],
        'valence': rhythm['valence'],
        'tempo': rhythm['tempo'],
        'loudness': rhythm['loudness'],
        'acousticness': extractor(audio_signal)[0]['acousticness'],
        'instrumentalness': extractor(audio_signal)[0]['instrumentalness'],
        'speechiness': extractor(audio_signal)[0]['speechiness'],
        'popularity': rhythm['popularity'],
    }
    return features

data = pd.read_csv("data.csv")
user_data = pd.read_csv("user_data_v2.csv")
number_cols = [
    'valence', 'acousticness', 'danceability', 'duration_ms', 'energy',
    'instrumentalness', 'key', 'liveness', 'loudness', 'mode',
    'popularity', 'speechiness', 'tempo'
]

song_scaler = StandardScaler()
song_features_scaled = song_scaler.fit_transform(data[number_cols])
song_kmeans = KMeans(n_clusters=20, random_state=42)
data['cluster_label'] = song_kmeans.fit_predict(song_features_scaled)

def build_autoencoder(input_dim, encoding_dim=8):
    input_layer = Input(shape=(input_dim,))
    encoded = Dense(128, activation='relu')(input_layer)
    encoded = Dense(64, activation='relu')(encoded)
    encoded = Dense(encoding_dim, activation='relu')(encoded)
    decoded = Dense(64, activation='relu')(encoded)
    decoded = Dense(128, activation='relu')(decoded)
    decoded = Dense(input_dim, activation='linear')(decoded)
    autoencoder = Model(input_layer, decoded)
    encoder = Model(input_layer, encoded)
    autoencoder.compile(optimizer='adam', loss='mse')
    return autoencoder, encoder

def train_autoencoder(X, epochs=20):
    autoencoder, encoder = build_autoencoder(X.shape[1])
    X_train, X_val = train_test_split(X, test_size=0.2, random_state=42)
    autoencoder.fit(X_train, X_train, epochs=epochs, batch_size=128,
                    validation_data=(X_val, X_val), verbose=1)
    return encoder

encoder = train_autoencoder(song_features_scaled)

def find_song(name, year, data):
    return data[(data['name'].str.lower() == name.lower()) & (data['year'] == year)].iloc[0]

def get_mean_vector(songs, data, cols):
    vectors = [find_song(s['name'], s['year'], data)[cols].values for s in songs]
    return np.mean(vectors, axis=0)

def cf_scores(user_data, target_user):
    user_item = user_data.pivot_table(index='user_id', columns='song_name', values='rating').fillna(0)
    sim_matrix = cosine_similarity(user_item.T)
    sim_df = pd.DataFrame(sim_matrix, index=user_item.columns, columns=user_item.columns)
    user_ratings = user_item.loc[target_user]
    scores = sim_df.dot(user_ratings) / (sim_df.sum(axis=1) + 1e-8)
    return scores

def hybrid_recommendation(fav_songs, data, user_data, encoder, cols, target_user, top_n=10):
    mean_vec = get_mean_vector(fav_songs, data, cols)
    mean_vec_scaled = song_scaler.transform(mean_vec.reshape(1, -1))
    cluster_label = song_kmeans.predict(mean_vec_scaled)[0]
    candidates = data[data['cluster_label'] == cluster_label].copy()
    candidate_features = song_scaler.transform(candidates[cols])
    encoded_candidates = encoder.predict(candidate_features)
    encoded_mean_vec = encoder.predict(mean_vec_scaled)
    candidates['ae_score'] = 1 - cdist(encoded_mean_vec, encoded_candidates, 'cosine')[0]
    scaler_ae = MinMaxScaler()
    candidates['ae_score'] = scaler_ae.fit_transform(candidates[['ae_score']])
    scores = cf_scores(user_data, target_user)
    candidates['cf_score'] = candidates['name'].map(scores).fillna(0)
    scaler_cf = MinMaxScaler()
    candidates['cf_score'] = scaler_cf.fit_transform(candidates[['cf_score']])
    candidates['final_score'] = 0.5 * candidates['ae_score'] + 0.5 * candidates['cf_score']
    final_recs = candidates.nlargest(top_n, 'final_score')
    return final_recs[['name', 'year', 'artists', 'final_score']]

def analyze_music_emotion(features):
    weights = {
        'valence': 0.3,
        'energy': 0.3,
        'danceability': 0.2,
        'liveness': 0.1,
        'speechiness': 0.1
    }

    weighted_sum = (features['valence'] * weights['valence'] +
                    features['energy'] * weights['energy'] +
                    features['danceability'] * weights['danceability'] +
                    features['liveness'] * weights['liveness'] +
                    features['speechiness'] * weights['speechiness'])

    if weighted_sum > 0.75:
        return "非常愉悦"
    elif 0.6 < weighted_sum <= 0.75:
        return "愉悦"
    elif 0.4 < weighted_sum <= 0.6:
        return "放松"
    elif 0.2 < weighted_sum <= 0.4:
        return "悲伤"
    elif weighted_sum <= 0.2:
        return "紧张"
    else:
        return "中性"

def plot_cluster_distribution(data):
    plt.figure(figsize=(10, 6))
    sns.countplot(x='cluster_label', data=data, palette='viridis')
    plt.title('Cluster Distribution of Songs', fontsize=14)
    plt.xlabel('Cluster Label', fontsize=14)
    plt.ylabel('Count', fontsize=14)
    plt.show()

def plot_pca_clusters(features_scaled, labels):
    pca = PCA(n_components=2)
    pca_result = pca.fit_transform(features_scaled)
    plt.figure(figsize=(10, 8))
    sns.scatterplot(
        x=pca_result[:, 0],
        y=pca_result[:, 1],
        hue=labels,
        palette='viridis',
        legend='full',
        alpha=0.5
    )
    plt.title('PCA of Song Clusters')
    plt.xlabel('PCA Component 1')
    plt.ylabel('PCA Component 2')
    plt.legend(title='Cluster')
    plt.show()

if __name__ == "__main__":
    audio_file = "path_to_your_audio_file.mp3" 
    audio_features = extract_audio_features(audio_file)
    print("音频特征：", audio_features)
    favorite_songs = [{'name': '梦一场', 'year': 1999}]
    target_user = user_data['user_id'].iloc[0]
    recommendations = hybrid_recommendation(favorite_songs, data, user_data, encoder, number_cols, target_user)
    print("\n推荐结果:")
    print(recommendations)
    plot_pca_clusters(song_features_scaled, data['cluster_label'])
    emotion = analyze_music_emotion(audio_features)
    print(f"\n当前音乐的情感分析结果：{emotion}")
