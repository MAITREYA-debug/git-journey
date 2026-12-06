
import pandas as pd
from sklearn.preprocessing import MinMaxScaler, LabelEncoder

# Create a sample dataset
data = {
    'Name': ['Amit', 'Rahul', 'Priya', 'Sneha', 'Amit'],
    'Age': [20, 21, None, 22, 20],
    'Marks': [85, 90, 78, None, 85],
    'Gender': ['Male', 'Male', 'Female', 'Female', 'Male']
}

df = pd.DataFrame(data)

print("Original Dataset:")
print(df)

# Check missing values
print("\nMissing Values:")
print(df.isnull().sum())

# Handle missing values
df['Age'] = df['Age'].fillna(df['Age'].mean())
df['Marks'] = df['Marks'].fillna(df['Marks'].mean())

# Remove duplicate records
df = df.drop_duplicates()

# Encode categorical data
le = LabelEncoder()
df['Gender'] = le.fit_transform(df['Gender'])

# Normalize numerical data
scaler = MinMaxScaler()
df[['Age', 'Marks']] = scaler.fit_transform(
    df[['Age', 'Marks']]
)

print("\nPreprocessed Dataset:")
print(df)

print("\nRemaining Missing Values:")
print(df.isnull().sum())
