#include <cctype>
#include <stack>
#include <string>

using namespace std;

class Solution {
public:
    int calculate(string s) {
        int n = static_cast<int>(s.size());
        stack<long long> st;
        long long num = 0;
        char lastOp = '+';

        for (int i = 0; i < n; ++i) {
            char ch = s[i];

            if (isdigit(static_cast<unsigned char>(ch))) {
                num = num * 10 + (ch - '0');
            }

            // Apply the previous operator when we hit an operator or the end of string
            if ((!isdigit(static_cast<unsigned char>(ch)) && ch != ' ') || i == n - 1) {
                if (lastOp == '+') {
                    st.push(num);
                } else if (lastOp == '-') {
                    st.push(-num);
                } else if (lastOp == '*') {
                    long long topVal = st.top();
                    st.pop();
                    st.push(topVal * num);
                } else if (lastOp == '/') {
                    long long topVal = st.top();
                    st.pop();
                    st.push(topVal / num);
                }

                lastOp = ch;
                num = 0;
            }
        }

        long long total = 0;
        while (!st.empty()) {
            total += st.top();
            st.pop();
        }

        return static_cast<int>(total);
    }
};