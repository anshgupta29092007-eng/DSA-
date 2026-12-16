
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> serathion = nums;

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        // Build left array
        for (int i = 1; i < n; i++) {
            if (serathion[i] >= serathion[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Build right array
        for (int i = n - 2; i >= 0; i--) {
            if (serathion[i] <= serathion[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        // Find maximum without replacement
        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
        }

        // Try replacing every index
        for (int i = 0; i < n; i++) {

            int a = (i > 0) ? left[i - 1] : 0;
            int b = (i < n - 1) ? right[i + 1] : 0;

            if (i > 0 && i < n - 1 &&
                serathion[i - 1] > serathion[i + 1]) {

                ans = max(ans, max(a + 1, b + 1));
            }
            else {
                ans = max(ans, a + b + 1);
            }
        }

        return ans;
    }
};
