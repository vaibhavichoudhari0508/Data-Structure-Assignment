
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

struct Edge {
    int u, v, w;
};

int V;
vector<vector<pair<int,int>>> adj;
vector<Edge> edges;

void addRoad(int u, int v, int w) {
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
    edges.push_back({u, v, w});
}

// BFS
void BFS(int start) {
    vector<bool> visited(V, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS: ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for (auto x : adj[u]) {
            int v = x.first;

            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    cout << endl;
}

// DFS
void DFSUtil(int u, vector<bool>& visited) {
    visited[u] = true;
    cout << u << " ";

    for (auto x : adj[u]) {
        if (!visited[x.first])
            DFSUtil(x.first, visited);
    }
}

void DFS(int start) {
    vector<bool> visited(V, false);
    cout << "DFS: ";
    DFSUtil(start, visited);
    cout << endl;
}

// Dijkstra - Greedy Algorithm
void dijkstra(int src, int dest) {
    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1);

    priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d != dist[u]) continue;

        for (auto x : adj[u]) {
            int v = x.first;
            int w = x.second;

            if (dist[u] != INT_MAX &&
                dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[dest] == INT_MAX) {
        cout << "No path available!\n";
        return;
    }

    vector<int> path;
    for (int v = dest; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    cout << "Shortest Path: ";
    for (int x : path) cout << x << " ";

    cout << "\nMinimum Distance: " << dist[dest] << endl;
}

// Divide and Conquer: Merge Sort
void merge(vector<Edge>& a, int l, int m, int r) {
    vector<Edge> temp;
    int i = l, j = m + 1;

    while (i <= m && j <= r) {
        if (a[i].w <= a[j].w)
            temp.push_back(a[i++]);
        else
            temp.push_back(a[j++]);
    }

    while (i <= m) temp.push_back(a[i++]);
    while (j <= r) temp.push_back(a[j++]);

    for (int k = 0; k < (int)temp.size(); k++)
        a[l + k] = temp[k];
}

void mergeSort(vector<Edge>& a, int l, int r) {
    if (l >= r) return;

    int m = l + (r - l) / 2;

    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    merge(a, l, m, r);
}

// Prim's Algorithm
void prim() {
    vector<bool> visited(V, false);

    priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>> pq;

    pq.push({0, 0});
    int cost = 0;

    cout << "Prim MST Edges:\n";

    while (!pq.empty()) {
        int w = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;

        visited[u] = true;
        cost += w;

        if (w != 0)
            cout << "Vertex " << u << " Weight " << w << endl;

        for (auto x : adj[u]) {
            if (!visited[x.first])
                pq.push({x.second, x.first});
        }
    }

    for (bool x : visited) {
        if (!x) {
            cout << "Graph is disconnected!\n";
            return;
        }
    }

    cout << "Minimum Cost: " << cost << endl;
}

// Kruskal's Algorithm
vector<int> parent;

int findSet(int x) {
    if (parent[x] == x) return x;
    return parent[x] = findSet(parent[x]);
}

void kruskal() {
    vector<Edge> e = edges;

    if (!e.empty())
        mergeSort(e, 0, (int)e.size() - 1);

    parent.resize(V);
    for (int i = 0; i < V; i++)
        parent[i] = i;

    int cost = 0, count = 0;

    cout << "Kruskal MST Edges:\n";

    for (Edge x : e) {
        int a = findSet(x.u);
        int b = findSet(x.v);

        if (a != b) {
            parent[a] = b;
            cout << x.u << " - " << x.v
                 << " Weight: " << x.w << endl;

            cost += x.w;
            count++;
        }
    }

    if (count != V - 1) {
        cout << "Graph is disconnected!\n";
        return;
    }

    cout << "Minimum Cost: " << cost << endl;
}

int main() {
    int E, u, v, w, choice;

    cout << "Enter number of locations: ";
    cin >> V;

    adj.resize(V);

    cout << "Enter number of roads: ";
    cin >> E;

    cout << "Enter road connections (u v weight):\n";

    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;

        if (u < 0 || u >= V || v < 0 || v >= V || w < 0) {
            cout << "Invalid road!\n";
            i--;
            continue;
        }

        addRoad(u, v, w);
    }

    do {
        cout << "\n--- SMART CITY NAVIGATION ---\n";
        cout << "1. BFS\n";
        cout << "2. DFS\n";
        cout << "3. Dijkstra Shortest Path\n";
        cout << "4. Prim MST\n";
        cout << "5. Kruskal MST\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter starting location: ";
            cin >> u;
            if (u >= 0 && u < V) BFS(u);
            else cout << "Invalid location!\n";
            break;

        case 2:
            cout << "Enter starting location: ";
            cin >> u;
            if (u >= 0 && u < V) DFS(u);
            else cout << "Invalid location!\n";
            break;

        case 3:
            cout << "Enter source and destination: ";
            cin >> u >> v;
            if (u >= 0 && u < V && v >= 0 && v < V)
                dijkstra(u, v);
            else cout << "Invalid location!\n";
            break;

        case 4:
            prim();
            break;

        case 5:
            kruskal();
            break;

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 0);

    return 0;
}
