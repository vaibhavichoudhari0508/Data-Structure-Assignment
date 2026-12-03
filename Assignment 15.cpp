
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

struct Edge {
    int u, v, w;
};

int n;
vector<vector<pair<int,int>>> adj;
vector<Edge> edges;

// Add delivery route
void addRoute(int u, int v, int w) {
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
    edges.push_back({u, v, w});
}

// Find all reachable locations
void BFS(int start) {
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "Reachable Locations: ";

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

// DFS Traversal
void DFSUtil(int u, vector<bool>& visited) {
    visited[u] = true;
    cout << u << " ";

    for (auto x : adj[u]) {
        if (!visited[x.first])
            DFSUtil(x.first, visited);
    }
}

void DFS(int start) {
    vector<bool> visited(n, false);

    cout << "DFS Locations: ";
    DFSUtil(start, visited);
    cout << endl;
}

// Shortest delivery route using Dijkstra
void shortestRoute(int src, int dest) {
    vector<int> dist(n, INT_MAX);
    vector<int> parent(n, -1);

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
        cout << "Delivery Location Not Reachable!\n";
        return;
    }

    vector<int> path;

    for (int v = dest; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    cout << "Shortest Delivery Route: ";

    for (int x : path)
        cout << x << " ";

    cout << "\nTotal Delivery Distance: "
         << dist[dest] << endl;
}

// Disjoint Set for Kruskal
vector<int> parent;

int findSet(int x) {
    if (parent[x] == x) return x;
    return parent[x] = findSet(parent[x]);
}

// Minimum Cost Transportation Network
void kruskal() {
    vector<Edge> e = edges;

    sort(e.begin(), e.end(),
         [](Edge a, Edge b) {
             return a.w < b.w;
         });

    parent.resize(n);

    for (int i = 0; i < n; i++)
        parent[i] = i;

    int total = 0, count = 0;

    cout << "Minimum Cost Delivery Network:\n";

    for (Edge x : e) {
        int a = findSet(x.u);
        int b = findSet(x.v);

        if (a != b) {
            parent[a] = b;

            cout << x.u << " - " << x.v
                 << " Cost: " << x.w << endl;

            total += x.w;
            count++;
        }
    }

    if (count != n - 1) {
        cout << "All locations cannot be connected!\n";
        return;
    }

    cout << "Minimum Transportation Cost: "
         << total << endl;
}

int main() {
    int E, u, v, w, choice;

    cout << "Enter number of delivery locations: ";
    cin >> n;

    adj.resize(n);

    cout << "Enter number of delivery routes: ";
    cin >> E;

    cout << "Enter route connections (u v distance):\n";

    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;

        if (u < 0 || u >= n || v < 0 || v >= n || w < 0) {
            cout << "Invalid route!\n";
            i--;
            continue;
        }

        addRoute(u, v, w);
    }

    do {
        cout << "\n--- COURIER DELIVERY SYSTEM ---\n";
        cout << "1. Find Reachable Locations (BFS)\n";
        cout << "2. Explore Routes (DFS)\n";
        cout << "3. Shortest Delivery Route\n";
        cout << "4. Minimum Cost Transportation Network\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter warehouse location: ";
            cin >> u;
            if (u >= 0 && u < n) BFS(u);
            else cout << "Invalid location!\n";
            break;

        case 2:
            cout << "Enter starting location: ";
            cin >> u;
            if (u >= 0 && u < n) DFS(u);
            else cout << "Invalid location!\n";
            break;

        case 3:
            cout << "Enter source and destination: ";
            cin >> u >> v;
            if (u >= 0 && u < n && v >= 0 && v < n)
                shortestRoute(u, v);
            else cout << "Invalid location!\n";
            break;

        case 4:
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
