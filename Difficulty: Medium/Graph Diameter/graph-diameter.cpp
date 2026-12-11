class Solution {
  public:
    int diameter(vector<vector<int>>& adj) {

        int n = adj.size();

        auto bfs = [&](int src) {
            vector<int> dist(n, -1);
            queue<int> q;

            q.push(src);
            dist[src] = 0;

            int farthest = src;

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                if (dist[node] > dist[farthest]) {
                    farthest = node;
                }

                for (int neighbor : adj[node]) {
                    if (dist[neighbor] == -1) {
                        dist[neighbor] = dist[node] + 1;
                        q.push(neighbor);
                    }
                }
            }

            return make_pair(farthest, dist[farthest]);
        };

        int farthest = bfs(0).first;

        return bfs(farthest).second;
    }
};