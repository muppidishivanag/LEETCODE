#include <string>

using namespace std;

class Solution {
public:
    int numDecodings(string s) {
        int n = static_cast<int>(s.size());
        if (n == 0 || s[0] == '0') {
            return 0;
        }

        // prev2 = dp[i - 2], prev1 = dp[i - 1]
        int prev2 = 1; // dp[0]
        int prev1 = 1; // dp[1] since s[0] != '0'

        for (int i = 2; i <= n; ++i) {
            int current = 0;

            // 1. Single digit s[i - 1] must be in '1'..'9'
            if (s[i - 1] != '0') {
                current += prev1;
            }

            // 2. Two digits s[i - 2..i - 1] must be in "10".."26"
            if (s[i - 2] == '1' || (s[i - 2] == '2' && s[i - 1] <= '6')) {
                current += prev2;
            }

            prev2 = prev1;
            prev1 = current;
        }

        return prev1;
    }
};