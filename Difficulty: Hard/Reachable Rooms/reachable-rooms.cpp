
class Solution {
  public:
    int reachableRooms(int n, vector<vector<int>>& gates) {

        vector<vector<int>> adj(n), rev(n);

        for (auto &e : gates) {
            int u = e[0] - 1;
            int v = e[1] - 1;

            adj[u].push_back(v);
            rev[v].push_back(u);
        }

        vector<int> vis(n, 0), order;

        function<void(int)> dfs1 = [&](int u) {
            vis[u] = 1;

            for (int v : adj[u]) {
                if (!vis[v]) {
                    dfs1(v);
                }
            }

            order.push_back(u);
        };

        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                dfs1(i);
            }
        }

        fill(vis.begin(), vis.end(), 0);

        vector<int> comp(n, -1);
        vector<int> sz;

        function<void(int, int, int&)> dfs2 =
            [&](int u, int id, int &cnt) {
                vis[u] = 1;
                comp[u] = id;
                cnt++;

                for (int v : rev[u]) {
                    if (!vis[v]) {
                        dfs2(v, id, cnt);
                    }
                }
            };

        int total = 0;

        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];

            if (!vis[u]) {
                int cnt = 0;
                dfs2(u, total, cnt);
                sz.push_back(cnt);
                total++;
            }
        }

        vector<int> out(total, 0);

        for (int u = 0; u < n; u++) {
            for (int v : adj[u]) {
                if (comp[u] != comp[v]) {
                    out[comp[u]]++;
                }
            }
        }

        int ans = 0, sink = 0;

        for (int i = 0; i < total; i++) {
            if (out[i] == 0) {
                ans = sz[i];
                sink++;
            }
        }

        return sink == 1 ? ans : 0;
    }
};
