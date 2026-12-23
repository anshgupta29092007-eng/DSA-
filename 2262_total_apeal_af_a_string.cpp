
class Solution {
public:
    long long appealSum(string s) {
        long long ans = 0;
        int last[26];

        for(int i = 0; i < 26; i++) {
            last[i] = -1;
        }

        long long curr = 0;

        for(int i = 0; i < s.size(); i++) {
            int ch = s[i] - 'a';

            curr += i - last[ch];

            ans += curr;

            last[ch] = i;
        }

        return ans;
    }
};
