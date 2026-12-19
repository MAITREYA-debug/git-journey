
import pandas as pd
import plotly.express as px
import streamlit as st

# Step 1: Load dataset
df = pd.read_csv("amazon_prime_titles.csv")

# Step 2: Data preprocessing
df["country"] = df["country"].fillna("Unknown")
df["listed_in"] = df["listed_in"].fillna("Unknown")
df["description"] = df["description"].fillna("No description available")

df["release_year"] = pd.to_numeric(
    df["release_year"], errors="coerce"
)

# Step 3: Dashboard configuration
st.set_page_config(
    page_title="Amazon Prime Dashboard",
    layout="wide"
)

st.title("Amazon Prime Dataset Analysis")
st.write("Interactive Dashboard of Movies and TV Shows")

# Step 4: Sidebar filters
st.sidebar.header("Dashboard Filters")

content_types = st.sidebar.multiselect(
    "Select Content Type",
    df["type"].dropna().unique(),
    default=df["type"].dropna().unique().tolist()
)

years = df["release_year"].dropna()

year_range = st.sidebar.slider(
    "Select Release Year",
    int(years.min()),
    int(years.max()),
    (int(years.min()), int(years.max()))
)

# Filter dataset
filtered_df = df[
    (df["type"].isin(content_types)) &
    (df["release_year"].between(year_range[0], year_range[1]))
].copy()

# Step 5: Summary
st.subheader("Dataset Summary")

col1, col2, col3 = st.columns(3)

col1.metric("Total Titles", len(filtered_df))

col2.metric(
    "Movies",
    len(filtered_df[filtered_df["type"] == "Movie"])
)

col3.metric(
    "TV Shows",
    len(filtered_df[filtered_df["type"] == "TV Show"])
)

st.divider()

# i. Donut Chart
st.subheader("i. Percentage of Movies and TV Shows")

type_count = filtered_df["type"].value_counts().reset_index()
type_count.columns = ["Type", "Count"]

fig1 = px.pie(
    type_count,
    names="Type",
    values="Count",
    hole=0.5,
    title="Movies and TV Shows Percentage"
)

st.plotly_chart(fig1, width="stretch")

# ii. Area Chart
st.subheader("ii. Release Year by Content Type")

year_data = filtered_df.groupby(
    ["release_year", "type"]
).size().reset_index(name="Total Shows")

fig2 = px.area(
    year_data,
    x="release_year",
    y="Total Shows",
    color="type",
    title="Release Year Distribution by Type"
)

st.plotly_chart(fig2, width="stretch")

# iii. Horizontal Bar Chart
st.subheader("iii. Top 10 Genres")

genre_data = filtered_df[
    filtered_df["listed_in"] != "Unknown"
].copy()

genre_data["listed_in"] = genre_data["listed_in"].str.split(", ")
genre_data = genre_data.explode("listed_in")

top_genres = genre_data["listed_in"].value_counts().head(10)

genre_df = top_genres.reset_index()
genre_df.columns = ["Genre", "Total Shows"]

fig3 = px.bar(
    genre_df.sort_values("Total Shows"),
    x="Total Shows",
    y="Genre",
    orientation="h",
    title="Top 10 Genres"
)

st.plotly_chart(fig3, width="stretch")

# iv. Map - Total Shows by Country
st.subheader("iv. Total Shows by Country")

country_data = filtered_df[
    filtered_df["country"] != "Unknown"
].copy()

country_data["country"] = country_data["country"].str.split(", ")
country_data = country_data.explode("country")

country_count = country_data["country"].value_counts().reset_index()
country_count.columns = ["Country", "Total Shows"]

# Convert country names into ISO-3 codes
country_codes = {
    "United States": "USA",
    "United Kingdom": "GBR",
    "India": "IND",
    "Canada": "CAN",
    "Japan": "JPN",
    "South Korea": "KOR",
    "China": "CHN",
    "France": "FRA",
    "Germany": "DEU",
    "Spain": "ESP",
    "Italy": "ITA",
    "Australia": "AUS",
    "Brazil": "BRA",
    "Mexico": "MEX",
    "Turkey": "TUR",
    "Thailand": "THA",
    "Egypt": "EGY",
    "Nigeria": "NGA",
    "South Africa": "ZAF",
    "Indonesia": "IDN",
    "Ireland": "IRL",
    "New Zealand": "NZL",
    "Argentina": "ARG",
    "Sweden": "SWE",
    "Denmark": "DNK",
    "Netherlands": "NLD",
    "Belgium": "BEL",
    "Russia": "RUS",
    "Singapore": "SGP",
    "Taiwan": "TWN",
    "Philippines": "PHL",
    "Pakistan": "PAK",
    "Israel": "ISR",
    "Poland": "POL",
    "Norway": "NOR",
    "Switzerland": "CHE",
    "Austria": "AUT",
    "Finland": "FIN",
    "Chile": "CHL",
    "Colombia": "COL",
    "Saudi Arabia": "SAU",
    "United Arab Emirates": "ARE"
}

country_count["ISO"] = country_count["Country"].map(country_codes)

map_data = country_count.dropna(subset=["ISO"])

fig4 = px.choropleth(
    map_data,
    locations="ISO",
    locationmode="ISO-3",
    color="Total Shows",
    hover_name="Country",
    color_continuous_scale="Blues",
    title="Total Amazon Prime Shows by Country"
)

st.plotly_chart(fig4, width="stretch")

st.caption(
    "Countries not included in the country code mapping are excluded from the map."
)

# v. Text Sheet - Movie Description
st.subheader("v. Movie and TV Show Descriptions")

if not filtered_df.empty:

    selected_title = st.selectbox(
        "Select a Movie or TV Show",
        sorted(filtered_df["title"].dropna().unique())
    )

    selected_data = filtered_df[
        filtered_df["title"] == selected_title
    ].iloc[0]

    st.write("Title:", selected_data["title"])
    st.write("Type:", selected_data["type"])
    st.write("Release Year:", selected_data["release_year"])
    st.write("Genre:", selected_data["listed_in"])

    st.write("Description:")
    st.info(selected_data["description"])

else:
    st.warning("No titles available for selected filters.")

# vi. Interactive Dashboard - Dataset Table
st.divider()

st.subheader("vi. Complete Dataset")

st.dataframe(
    filtered_df[
        ["title", "type", "release_year",
         "country", "listed_in", "description"]
    ],
    width="stretch"
)

st.success("Amazon Prime Dashboard Created Successfully!")
