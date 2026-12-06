
from sklearn.datasets import load_iris  # pyright: ignore[reportMissingModuleSource]
from sklearn.preprocessing import StandardScaler  # pyright: ignore[reportMissingModuleSource]
from sklearn.decomposition import PCA  # pyright: ignore[reportMissingModuleSource]

# Load Iris dataset 
iris = load_iris()
X = iris.data

print("Original Dataset Shape:", X.shape)

# Standardize the dataset
scaler = StandardScaler()
X_scaled = scaler.fit_transform(X)

# Apply PCA to reduce dimensions to 2
pca = PCA(n_components=2)
X_pca = pca.fit_transform(X_scaled)

# Display reduced dataset
print("Reduced Dataset Shape:", X_pca.shape)
print("\nFirst 5 Rows of Reduced Dataset:")
print(X_pca[:5])

# Display explained variance
print("\nExplained Variance Ratio:")
print(pca.explained_variance_ratio_)

print("\nTotal Explained Variance:",
      sum(pca.explained_variance_ratio_))
