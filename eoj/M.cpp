#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, S, D;
    if (!(cin >> N >> M >> S >> D)) return 0;

    vector<vector<tuple<int, int, int>>> adj(N);
    for (int i = 0; i < M; i++) {
        int u, v, len, fee;
        cin >> u >> v >> len >> fee;
        adj[u].push_back({v, len, fee});
        adj[v].push_back({u, len, fee});
    }

    const long long INF = (1LL << 60);
    vector<long long> dist(N, INF), cost(N, INF);
    vector<char> done(N, false);

    // Lexicographic Dijkstra: minimize (total length, total fee).
    priority_queue<tuple<long long, long long, int>,
                   vector<tuple<long long, long long, int>>,
                   greater<>> pq;

    dist[S] = 0;
    cost[S] = 0;
    pq.push({0, 0, S});

    while (!pq.empty()) {
        auto [d, c, u] = pq.top();
        pq.pop();
        if (done[u]) continue;
        done[u] = true;
        if (u == D) break;

        for (auto [v, len, fee] : adj[u]) {
            long long nd = d + len;
            long long nc = c + fee;
            if (nd < dist[v] || (nd == dist[v] && nc < cost[v])) {
                dist[v] = nd;
                cost[v] = nc;
                pq.push({nd, nc, v});
            }
        }
    }

    cout << dist[D] << ' ' << cost[D] << '\n';
    return 0;
}
