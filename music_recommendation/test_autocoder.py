import os
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import plotly.express as px

from tensorflow.keras.models import Model # type: ignore
from tensorflow.keras.layers import Input, Dense # type: ignore

from sklearn.model_selection import train_test_split
from sklearn.cluster import KMeans
from sklearn.preprocessing import StandardScaler
from sklearn.pipeline import Pipeline
from sklearn.manifold import TSNE
from sklearn.decomposition import PCA
from sklearn.metrics import euclidean_distances
from scipy.spatial.distance import cdist
from collections import defaultdict

data = pd.read_csv("data.csv")
genre_data = pd.read_csv("data_by_genres.csv")
year_data = pd.read_csv("data_by_year.csv")
# === 提取真正数值型特征列 ===
# 强制去除不该参与训练的列
excluded_cols = ['name', 'artists', 'id', 'release_date', 'explicit']
X_song = data.drop(columns=excluded_cols, errors='ignore')

# 去掉所有非数值列、字符串、带空格列名等
X_song = X_song.select_dtypes(include=[np.number])
X_song.columns = X_song.columns.str.strip()  # 移除多余空格

number_cols = list(X_song.columns)
print("✅ 训练使用的特征列：", number_cols)
