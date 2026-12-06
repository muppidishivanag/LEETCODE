#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> result;
        int n = static_cast<int>(s.size());
        if (n < 4 || n > 12) {
            return result;
        }

        string current;
        backtrack(s, 0, 0, current, result);
        return result;
    }

private:
    bool isValidSegment(const string& s, int start, int len) const {
        if (len > 1 && s[start] == '0') {
            return false; // Leading zero disallowed for multi-digit octets
        }
        if (len == 3) {
            int val = (s[start] - '0') * 100 +
                      (s[start + 1] - '0') * 10 +
                      (s[start + 2] - '0');
            return val <= 255;
        }
        return true; // 1 or 2 digits (with no leading zero) are always in [0, 99]
    }

    void backtrack(const string& s, int start, int segment, string& current, vector<string>& result) {
        int n = static_cast<int>(s.size());
        int remainingChars = n - start;
        int remainingSegments = 4 - segment;

        // Prune if remaining digits cannot fit into remaining octets (1..3 digits each)
        if (remainingChars < remainingSegments || remainingChars > remainingSegments * 3) {
            return;
        }

        if (segment == 4) {
            if (start == n) {
                result.push_back(current);
            }
            return;
        }

        for (int len = 1; len <= 3 && start + len <= n; ++len) {
            if (!isValidSegment(s, start, len)) {
                continue;
            }

            size_t prevSize = current.size();
            if (segment > 0) {
                current.push_back('.');
            }
            current.append(s, start, len);

            backtrack(s, start + len, segment + 1, current, result);

            current.resize(prevSize); // Restore state on backtrack
        }
    }
};