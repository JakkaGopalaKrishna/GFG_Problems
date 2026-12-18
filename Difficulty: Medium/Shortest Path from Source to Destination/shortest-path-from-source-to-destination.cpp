
class Solution {
  public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {

        int V = adj.size();
        const long long INF = LLONG_MAX;

        vector<long long> dist1(V + 1, INF);
        vector<long long> dist2(V + 1, INF);

        auto dijkstra = [&](int start, vector<long long>& dist) {
            priority_queue<
                pair<long long, int>,
                vector<pair<long long, int>>,
                greater<pair<long long, int>>
            > pq;

            dist[start] = 0;
            pq.push({0, start});

            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();

                if (d != dist[u])
                    continue;

                for (auto &e : adj[u - 1]) {
                    int v = e[0];
                    int w = e[1];

                    if (d + w < dist[v]) {
                        dist[v] = d + w;
                        pq.push({dist[v], v});
                    }
                }
            }
        };

        dijkstra(src, dist1);

        if (dist1[dest] == INF)
            return {-1};

        dijkstra(dest, dist2);

        for (int i = 0; i < V; i++) {
            sort(adj[i].begin(), adj[i].end());
        }

        vector<int> path;
        vector<int> vis(V + 1, 0);

        int u = src;
        path.push_back(u);
        vis[u] = 1;

        while (u != dest) {
            bool found = false;

            for (auto &e : adj[u - 1]) {
                int v = e[0];
                int w = e[1];

                if (!vis[v] &&
                    dist1[u] + w + dist2[v] == dist1[dest]) {

                    path.push_back(v);
                    vis[v] = 1;
                    u = v;
                    found = true;
                    break;
                }
            }

            if (!found)
                return {-1};
        }

        return path;
    }
};
