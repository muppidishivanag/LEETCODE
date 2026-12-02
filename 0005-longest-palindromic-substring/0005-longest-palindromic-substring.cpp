#include <string>

using namespace std;

class Solution {
public:
    string longestPalindrome(string s) {
        int n = static_cast<int>(s.size());
        if (n == 0) {
            return "";
        }

        int bestStart = 0;
        int bestLen = 1;

        auto expandFromCenter = [&](int left, int right) {
            while (left >= 0 && right < n && s[left] == s[right]) {
                --left;
                ++right;
            }
            int currentLen = right - left - 1;
            if (currentLen > bestLen) {
                bestLen = currentLen;
                bestStart = left + 1;
            }
        };

        for (int i = 0; i < n; ++i) {
            expandFromCenter(i, i);
            expandFromCenter(i, i + 1);
        }

        return s.substr(bestStart, bestLen);
    }
};