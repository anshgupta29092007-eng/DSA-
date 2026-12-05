
class Solution {
public:
    string resultingString(string s) {
        string ans = "";

        for (int i = 0; i < s.size(); i++) {
            char c = s[i];

            if (!ans.empty()) {
                int diff = abs(ans.back() - c);

                if (diff == 1 || diff == 25) {
                    ans.pop_back();
                    continue;
                }
            }

            ans.push_back(c);
        }

        return ans;
    }
};
