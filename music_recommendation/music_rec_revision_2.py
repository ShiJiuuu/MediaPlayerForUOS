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

# --- Load and Prepare Data ---
data = pd.read_csv("data.csv")
user_data = pd.read_csv("user_data_v2.csv")

number_cols = [
    'valence', 'acousticness', 'danceability', 'duration_ms', 'energy',
    'instrumentalness', 'key', 'liveness', 'loudness', 'mode',
    'popularity', 'speechiness', 'tempo'
]

# --- Clustering Pipeline ---
song_scaler = StandardScaler()
song_features_scaled = song_scaler.fit_transform(data[number_cols])

song_kmeans = KMeans(n_clusters=20, random_state=42)
data['cluster_label'] = song_kmeans.fit_predict(song_features_scaled)

# --- Autoencoder Module ---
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

# --- Helper Functions ---
def find_song(name, year, data):
    return data[(data['name'].str.lower() == name.lower()) & (data['year'] == year)].iloc[0]

def get_mean_vector(songs, data, cols):
    vectors = [find_song(s['name'], s['year'], data)[cols].values for s in songs]
    return np.mean(vectors, axis=0)

# --- Collaborative Filtering ---
def cf_scores(user_data, target_user):
    user_item = user_data.pivot_table(index='user_id', columns='song_name', values='rating').fillna(0)
    sim_matrix = cosine_similarity(user_item.T)
    sim_df = pd.DataFrame(sim_matrix, index=user_item.columns, columns=user_item.columns)
    user_ratings = user_item.loc[target_user]
    scores = sim_df.dot(user_ratings) / (sim_df.sum(axis=1) + 1e-8)
    return scores

# --- Hybrid Recommendation ---
def hybrid_recommendation(fav_songs, data, user_data, encoder, cols, target_user, top_n=10):
    mean_vec = get_mean_vector(fav_songs, data, cols)
    mean_vec_scaled = song_scaler.transform(mean_vec.reshape(1, -1))
    cluster_label = song_kmeans.predict(mean_vec_scaled)[0]
    candidates = data[data['cluster_label'] == cluster_label].copy()

    candidate_features = song_scaler.transform(candidates[cols])
    encoded_candidates = encoder.predict(candidate_features)
    encoded_mean_vec = encoder.predict(mean_vec_scaled)
    candidates['ae_score'] = 1 - cdist(encoded_mean_vec, encoded_candidates, 'cosine')[0]
    candidates = candidates.nlargest(top_n * 3, 'ae_score')

    scores = cf_scores(user_data, target_user)
    candidates['cf_score'] = candidates['name'].map(scores).fillna(0)
    candidates['cf_score'] = MinMaxScaler().fit_transform(candidates[['cf_score']])

    candidates['final_score'] = 0.3 * candidates['ae_score'] + 0.7 * candidates['cf_score']
    final_recs = candidates.nlargest(top_n, 'final_score')

    return final_recs[['name', 'year', 'artists', 'final_score']]

# --- Visualization Functions ---
def plot_cluster_distribution(data):
    plt.figure(figsize=(10, 6))
    sns.countplot(x='cluster_label', data=data, palette='viridis')
    plt.title('Cluster Distribution of Songs',fontsize=14)
    plt.xlabel('Cluster Label',fontsize=14)
    plt.ylabel('Count',fontsize=14)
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


# --- Main Usage ---
if __name__ == "__main__":
    favorite_songs = data.sample(n=3)[['name', 'year']].to_dict(orient='records')
    print("favorite_songs:")
    for song in favorite_songs:
        print(f"{song['name']} ({song['year']})")
    target_user = user_data['user_id'].iloc[0]
    
    plot_cluster_distribution(data)
    plot_pca_clusters(song_features_scaled, data['cluster_label'])

    recommendations = hybrid_recommendation(
        favorite_songs, data, user_data, encoder, number_cols, target_user
    )

    print(recommendations)


# --- Main Usage ---
#if __name__ == "__main__":
#    favorite_songs = [
#        {'name': '夢一場', 'year': 1999},
#        {'name': 'Love Story', 'year': 2008},
#        {'name': 'Someone Like You', 'year': 2011},
#    ]
#    target_user = user_data['user_id'].iloc[0]
#
#    plot_cluster_distribution(data)
#    plot_pca_clusters(song_features_scaled, data['cluster_label'])
#
#    recommendations = hybrid_recommendation(
#        favorite_songs, data, user_data, encoder, number_cols, target_user
#    )
#
#    print(recommendations)