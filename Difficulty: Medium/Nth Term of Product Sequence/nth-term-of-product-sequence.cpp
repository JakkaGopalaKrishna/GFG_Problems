
class Solution {
  public:
    const long long MOD = 1e9 + 7;

    long long power(long long a, long long b) {
        long long res = 1;

        while (b > 0) {
            if (b & 1)
                res = (res * a) % MOD;

            a = (a * a) % MOD;
            b >>= 1;
        }

        return res;
    }

    int findNthTerm(int n, vector<int>& arr) {
        int k = arr.size();

        vector<long long> dp(n + 1);
        long long product = 1;

        for (int i = 0; i < k; i++) {
            dp[i] = arr[i] % MOD;
            product = (product * dp[i]) % MOD;
        }

        for (int i = k; i <= n; i++) {
            dp[i] = product;

            product = (product * dp[i]) % MOD;

            long long inverse = power(dp[i - k], MOD - 2);

            product = (product * inverse) % MOD;
        }

        return dp[n];
    }
};
