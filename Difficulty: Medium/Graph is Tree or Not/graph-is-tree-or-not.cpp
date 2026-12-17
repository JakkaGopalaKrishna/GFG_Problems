
class Solution {
  public:
    bool isTree(int V, vector<vector<int>> &edges) {

        if (edges.size() != V - 1)
            return false;

        vector<vector<int>> adj(V);

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> vis(V, 0);
        queue<int> q;

        q.push(0);
        vis[0] = 1;

        int count = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            count++;

            for (int v : adj[u]) {
                if (!vis[v]) {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }

        return count == V;
    }
};
