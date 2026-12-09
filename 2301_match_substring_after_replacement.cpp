
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        
        bool mp[128][128] = {};

        // Store allowed replacements
        for (auto &v : mappings) {
            mp[v[0]][v[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Check every possible window
        for (int i = 0; i <= n - m; i++) {
            
            bool flag = true;

            for (int j = 0; j < m; j++) {
                
                char a = sub[j];
                char b = s[i + j];

                // Characters must match or be replaceable
                if (a != b && !mp[a][b]) {
                    flag = false;
                    break;
                }
            }

            if (flag) {
                return true;
            }
        }

        return false;
    }
};
