class Solution {
  public:
    vector<int> rotation(int n) {
        vector<int> ans(n + 1);
        vector<int> bit(n + 1, 0);

        // Initialize all positions as empty
        for (int i = 1; i <= n; i++) {
            bit[i] = i & -i;
        }

        auto update = [&](int i, int val) {
            while (i <= n) {
                bit[i] += val;
                i += i & -i;
            }
        };

        auto query = [&](int i) {
            int sum = 0;
            while (i > 0) {
                sum += bit[i];
                i -= i & -i;
            }
            return sum;
        };

        int pos = 0;

        for (int k = 1; k <= n; k++) {
            int remaining = n - k + 1;

            // Move k positions and find the next empty position
            pos = (pos + k) % remaining;

            int l = 1, r = n;

            // Find the (pos + 1)-th empty position
            while (l < r) {
                int mid = (l + r) / 2;

                if (query(mid) >= pos + 1)
                    r = mid;
                else
                    l = mid + 1;
            }

            ans[l] = k;
            update(l, -1);
        }

        return vector<int>(ans.begin() + 1, ans.end());
    }
};