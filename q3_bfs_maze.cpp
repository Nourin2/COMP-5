/* NOURIN ZAMAN */
// Q3: BFS shortest path for the converted maze graph (24 nodes)

#include <bits/stdc++.h>
using namespace std;

static void add_edge(vector<vector<int>>& adj, int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

// BFS that stops as soon as destination is discovered.
static bool bfs_shortest_path(const vector<vector<int>>& adj, int src, int dest,
                              vector<int>& pred, vector<int>& dist) {
    int n = (int)adj.size();
    vector<bool> visited(n, false);
    pred.assign(n, -1);
    dist.assign(n, INT_MAX);

    queue<int> q;
    visited[src] = true;
    dist[src] = 0;
    q.push(src);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                pred[v] = u;
                dist[v] = dist[u] + 1;
                q.push(v);
                if (v == dest) return true; // stop early
            }
        }
    }
    return false;
}

int main() {
    const int V = 24;              // nodes are 1..24 in the maze figure
    const int src = 0;             // node 1 in 0-based index
    const int dest = 23;           // node 24 in 0-based index

    vector<vector<int>> adj(V);

    // Converted maze graph edges (0-based), same structure as the figure.
    add_edge(adj, 0, 1);
    add_edge(adj, 1, 2);
    add_edge(adj, 1, 5);
    add_edge(adj, 5, 4);
    add_edge(adj, 5, 6);
    add_edge(adj, 6, 7);
    add_edge(adj, 6, 11);
    add_edge(adj, 4, 3);
    add_edge(adj, 4, 8);
    add_edge(adj, 11, 14);
    add_edge(adj, 11, 10);
    add_edge(adj, 8, 9);
    add_edge(adj, 8, 12);
    add_edge(adj, 14, 16);
    add_edge(adj, 14, 13);
    add_edge(adj, 12, 13);
    add_edge(adj, 12, 15);
    add_edge(adj, 16, 18);
    add_edge(adj, 16, 22);
    add_edge(adj, 15, 17);
    add_edge(adj, 15, 20);
    add_edge(adj, 13, 21);
    add_edge(adj, 22, 21);
    add_edge(adj, 22, 23);
    add_edge(adj, 20, 21);
    add_edge(adj, 20, 19);

    vector<int> pred, dist;
    bool ok = bfs_shortest_path(adj, src, dest, pred, dist);

    if (!ok) {
        cout << "Given source and destination are not connected\n";
        return 0;
    }

    // Reconstruct path from dest back to src using predecessor array.
    vector<int> path;
    for (int crawl = dest; crawl != -1; crawl = pred[crawl]) {
        path.push_back(crawl);
    }
    reverse(path.begin(), path.end());

    cout << "Path from the entrance to the exit is:\n";
    for (int v : path) cout << (v + 1) << " "; // print as 1..24
    cout << "\n\n";

    cout << "Number of nodes visited before reaching the exit is: " << dist[dest] << "\n";
    return 0;
}
