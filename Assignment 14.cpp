
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <string>
using namespace std;

struct Edge {
    int u, v, cost;
};

int n;
vector<string> airport;
vector<vector<pair<int,int>>> adj;
vector<Edge> edges;

void addFlight(int u, int v, int cost) {
    adj[u].push_back({v, cost});
    adj[v].push_back({u, cost});
    edges.push_back({u, v, cost});
}

void BFS(int start) {
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "Connected Airports (BFS): ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << airport[u] << " ";

        for (auto x : adj[u]) {
            if (!visited[x.first]) {
                visited[x.first] = true;
                q.push(x.first);
            }
        }
    }
    cout << endl;
}

void DFSUtil(int u, vector<bool>& visited) {
    visited[u] = true;
    cout << airport[u] << " ";

    for (auto x : adj[u]) {
        if (!visited[x.first])
            DFSUtil(x.first, visited);
    }
}

void DFS(int start) {
    vector<bool> visited(n, false);

    cout << "Connected Airports (DFS): ";
    DFSUtil(start, visited);
    cout << endl;
}

// Dijkstra's Shortest Flight Route
void dijkstra(int src, int dest) {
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
        cout << "No flight route available!\n";
        return;
    }

    vector<int> path;

    for (int v = dest; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    cout << "Shortest Flight Route: ";

    for (int x : path)
        cout << airport[x] << " ";

    cout << "\nMinimum Travel Cost: " << dist[dest] << endl;
}

// Divide and Conquer: Merge Sort
void merge(vector<Edge>& a, int l, int m, int r) {
    vector<Edge> temp;
    int i = l, j = m + 1;

    while (i <= m && j <= r) {
        if (a[i].cost <= a[j].cost)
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
    vector<bool> visited(n, false);

    priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>> pq;

    pq.push({0, 0});

    int total = 0;

    cout << "Prim Minimum Flight Network:\n";

    while (!pq.empty()) {
        int w = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;

        visited[u] = true;
        total += w;

        if (w != 0)
            cout << "Airport: " << airport[u]
                 << " Cost: " << w << endl;

        for (auto x : adj[u]) {
            if (!visited[x.first])
                pq.push({x.second, x.first});
        }
    }

    for (bool x : visited) {
        if (!x) {
            cout << "Airport network is disconnected!\n";
            return;
        }
    }

    cout << "Minimum Network Cost: " << total << endl;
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

    parent.resize(n);

    for (int i = 0; i < n; i++)
        parent[i] = i;

    int total = 0, count = 0;

    cout << "Kruskal Minimum Flight Network:\n";

    for (Edge x : e) {
        int a = findSet(x.u);
        int b = findSet(x.v);

        if (a != b) {
            parent[a] = b;

            cout << airport[x.u] << " - "
                 << airport[x.v]
                 << " Cost: " << x.cost << endl;

            total += x.cost;
            count++;
        }
    }

    if (count != n - 1) {
        cout << "Airport network is disconnected!\n";
        return;
    }

    cout << "Minimum Network Cost: " << total << endl;
}

int main() {
    int E, u, v, cost, choice;

    cout << "Enter number of airports: ";
    cin >> n;

    airport.resize(n);
    adj.resize(n);

    cout << "Enter airport names (one word each):\n";

    for (int i = 0; i < n; i++)
        cin >> airport[i];

    cout << "Enter number of flights: ";
    cin >> E;

    cout << "Enter flight connections using airport indexes and cost:\n";

    for (int i = 0; i < E; i++) {
        cin >> u >> v >> cost;

        if (u < 0 || u >= n || v < 0 || v >= n || cost < 0) {
            cout << "Invalid flight!\n";
            i--;
            continue;
        }

        addFlight(u, v, cost);
    }

    do {
        cout << "\n--- AIRLINE MANAGEMENT SYSTEM ---\n";
        cout << "1. BFS Traversal\n";
        cout << "2. DFS Traversal\n";
        cout << "3. Shortest Flight Route\n";
        cout << "4. Prim's Algorithm\n";
        cout << "5. Kruskal's Algorithm\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter starting airport index: ";
            cin >> u;
            if (u >= 0 && u < n) BFS(u);
            else cout << "Invalid airport!\n";
            break;

        case 2:
            cout << "Enter starting airport index: ";
            cin >> u;
            if (u >= 0 && u < n) DFS(u);
            else cout << "Invalid airport!\n";
            break;

        case 3:
            cout << "Enter source and destination indexes: ";
            cin >> u >> v;
            if (u >= 0 && u < n && v >= 0 && v < n)
                dijkstra(u, v);
            else cout << "Invalid airport!\n";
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
