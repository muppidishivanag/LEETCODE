#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int m = static_cast<int>(s1.size());
        int n = static_cast<int>(s2.size());
        int k = static_cast<int>(s3.size());

        if (m + n != k) {
            return false;
        }

        // dp[j] represents whether s3[0..i+j-1] is an interleaving of s1[0..i-1] and s2[0..j-1]
        vector<bool> dp(n + 1, false);

        for (int i = 0; i <= m; ++i) {
            for (int j = 0; j <= n; ++j) {
                if (i == 0 && j == 0) {
                    dp[j] = true;
                } else {
                    bool fromS1 = (i > 0) && dp[j] && (s1[i - 1] == s3[i + j - 1]);
                    bool fromS2 = (j > 0) && dp[j - 1] && (s2[j - 1] == s3[i + j - 1]);
                    dp[j] = fromS1 || fromS2;
                }
            }
        }

        return dp[n];
    }
};