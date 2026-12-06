#include <array>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isScramble(string s1, string s2) {
        int n = static_cast<int>(s1.size());
        if (n != static_cast<int>(s2.size())) {
            return false;
        }

        // memo[i1][i2][len]: -1 = unvisited, 0 = false, 1 = true
        memo.assign(n, vector<vector<int>>(n, vector<int>(n + 1, -1)));
        return dfs(s1, s2, 0, 0, n);
    }

private:
    vector<vector<vector<int>>> memo;

    bool hasSameChars(const string& s1, const string& s2, int i1, int i2, int len) const {
        array<int, 26> freq{};
        for (int offset = 0; offset < len; ++offset) {
            ++freq[s1[i1 + offset] - 'a'];
            --freq[s2[i2 + offset] - 'a'];
        }
        for (int count : freq) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }

    bool dfs(const string& s1, const string& s2, int i1, int i2, int len) {
        int& cached = memo[i1][i2][len];
        if (cached != -1) {
            return cached == 1;
        }

        if (s1.compare(i1, len, s2, i2, len) == 0) {
            cached = 1;
            return true;
        }

        if (!hasSameChars(s1, s2, i1, i2, len)) {
            cached = 0;
            return false;
        }

        for (int k = 1; k < len; ++k) {
            // Case 1: did not swap the two halves
            bool noSwap = dfs(s1, s2, i1, i2, k) &&
                          dfs(s1, s2, i1 + k, i2 + k, len - k);

            // Case 2: swapped the two halves
            bool swapped = dfs(s1, s2, i1, i2 + len - k, k) &&
                           dfs(s1, s2, i1 + k, i2, len - k);

            if (noSwap || swapped) {
                cached = 1;
                return true;
            }
        }

        cached = 0;
        return false;
    }
};