class Solution {
public:
    bool canMakeSubsequence(string s, string t) {

        int i0 = 0;
        int i1 = 0;

        for (int j = 0; j < t.size(); j++) {

            if (i1 < s.size() && s[i1] == t[j]) {
                i1++;
            }

            i1 = max(i1, i0 + 1);

            if (i0 < s.size() && s[i0] == t[j]) {
                i0++;
            }

            if (i1 == s.size()) {
                return true;
            }
        }

        return false;
    }
};
