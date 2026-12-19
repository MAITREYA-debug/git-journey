
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int n, matrix[10][10] = {0};
vector<int> adj[10];

// BFS
void BFS(int start) {
    bool visited[10] = {false};
    queue<int> q;

    q.push(start);
    visited[start] = true;

    cout << "BFS: ";

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        cout << v << " ";

        for (int u : adj[v]) {
            if (!visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }
    cout << endl;
}

// DFS
void DFS(int v, bool visited[]) {
    visited[v] = true;
    cout << v << " ";

    for (int u : adj[v])
        if (!visited[u])
            DFS(u, visited);
}

// Shortest Path using BFS
void shortestPath(int s, int d) {
    int parent[10];
    bool visited[10] = {false};
    queue<int> q;

    fill(parent, parent + 10, -1);
    q.push(s);
    visited[s] = true;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int u : adj[v]) {
            if (!visited[u]) {
                visited[u] = true;
                parent[u] = v;
                q.push(u);
            }
        }
    }

    if (!visited[d]) {
        cout << "No path found";
        return;
    }

    vector<int> path;
    for (int v = d; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    cout << "Shortest Path: ";
    for (int v : path)
        cout << v << " ";

    cout << "\nDistance: " << path.size() - 1;
}

int main() {
    int e, u, v, start, s, d;

    cout << "Enter vertices and edges: ";
    cin >> n >> e;

    cout << "Enter edges:\n";

    for (int i = 0; i < e; i++) {
        cin >> u >> v;
        matrix[u][v] = matrix[v][u] = 1;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << matrix[i][j] << " ";
        cout << endl;
    }

    cout << "\nAdjacency List:\n";
    for (int i = 0; i < n; i++) {
        cout << i << " -> ";
        for (int x : adj[i])
            cout << x << " ";
        cout << endl;
    }

    cout << "\nEnter starting vertex: ";
    cin >> start;

    BFS(start);

    bool visited[10] = {false};
    cout << "DFS: ";
    DFS(start, visited);

    cout << "\nEnter source and destination: ";
    cin >> s >> d;

    shortestPath(s, d);

    return 0;
}
