
class Solution {
  public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = arr.size();

        int left = 0;
        int ans = 0;
        long long sum = 0;

        multiset<int> st;

        for (int right = 0; right < n; right++) {
            sum += arr[right];
            st.insert(arr[right]);

            while (1LL * (*st.rbegin()) * (right - left + 1) - sum > k) {
                sum -= arr[left];
                st.erase(st.find(arr[left]));
                left++;
            }

            ans = max(ans, right - left + 1);
        }

        return ans;
    }
};
