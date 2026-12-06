#include <climits>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string minWindow(string s, string t) {
        int m = static_cast<int>(s.size());
        int n = static_cast<int>(t.size());
        if (m < n) {
            return "";
        }

        vector<int> need(128, 0);
        for (char c : t) {
            ++need[static_cast<unsigned char>(c)];
        }

        int missing = n;
        int left = 0;
        int bestStart = 0;
        int minLen = INT_MAX;

        for (int right = 0; right < m; ++right) {
            unsigned char rChar = static_cast<unsigned char>(s[right]);
            if (need[rChar] > 0) {
                --missing;
            }
            --need[rChar];

            while (missing == 0) {
                int windowLen = right - left + 1;
                if (windowLen < minLen) {
                    minLen = windowLen;
                    bestStart = left;
                }

                unsigned char lChar = static_cast<unsigned char>(s[left]);
                ++need[lChar];
                if (need[lChar] > 0) {
                    ++missing;
                }
                ++left;
            }
        }

        return (minLen == INT_MAX) ? "" : s.substr(bestStart, minLen);
    }
};