#include <string>

using namespace std;

class Solution {
public:
    string countAndSay(int n) {
        string current = "1";

        for (int step = 1; step < n; ++step) {
            string next;
            next.reserve(current.size() * 2);

            int m = static_cast<int>(current.size());
            int i = 0;
            while (i < m) {
                int j = i;
                while (j < m && current[j] == current[i]) {
                    ++j;
                }
                next += to_string(j - i);
                next.push_back(current[i]);
                i = j;
            }

            current = move(next);
        }

        return current;
    }
};