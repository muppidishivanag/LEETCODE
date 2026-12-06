#include <cctype>
#include <stack>
#include <string>

using namespace std;

class Solution {
public:
    int calculate(string s) {
        int n = static_cast<int>(s.size());
        stack<long long> st;
        long long result = 0;
        long long sign = 1;

        for (int i = 0; i < n; ++i) {
            char ch = s[i];

            if (isdigit(static_cast<unsigned char>(ch))) {
                long long num = 0;
                while (i < n && isdigit(static_cast<unsigned char>(s[i]))) {
                    num = num * 10 + (s[i] - '0');
                    ++i;
                }
                --i; // Adjust because the outer for-loop will increment i
                result += sign * num;
            } else if (ch == '+') {
                sign = 1;
            } else if (ch == '-') {
                sign = -1;
            } else if (ch == '(') {
                st.push(result);
                st.push(sign);
                result = 0;
                sign = 1;
            } else if (ch == ')') {
                long long prevSign = st.top();
                st.pop();
                long long prevResult = st.top();
                st.pop();
                result = prevResult + prevSign * result;
            }
        }

        return static_cast<int>(result);
    }
};