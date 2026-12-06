#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string multiply(string num1, string num2) {
        if (num1 == "0" || num2 == "0") {
            return "0";
        }

        int m = static_cast<int>(num1.size());
        int n = static_cast<int>(num2.size());
        vector<int> pos(m + n, 0);

        for (int i = m - 1; i >= 0; --i) {
            int d1 = num1[i] - '0';
            for (int j = n - 1; j >= 0; --j) {
                int d2 = num2[j] - '0';
                int sum = d1 * d2 + pos[i + j + 1];

                pos[i + j + 1] = sum % 10;
                pos[i + j] += sum / 10;
            }
        }

        string result;
        result.reserve(m + n);
        int idx = 0;
        while (idx < m + n && pos[idx] == 0) {
            ++idx;
        }
        while (idx < m + n) {
            result.push_back(static_cast<char>('0' + pos[idx]));
            ++idx;
        }

        return result.empty() ? "0" : result;
    }
};