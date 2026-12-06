#include <algorithm>
#include <stack>
#include <vector>

using namespace std;

class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) {
            return 0;
        }

        int rows = static_cast<int>(matrix.size());
        int cols = static_cast<int>(matrix[0].size());
        vector<int> heights(cols, 0);
        int maxArea = 0;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (matrix[r][c] == '1') {
                    ++heights[c];
                } else {
                    heights[c] = 0;
                }
            }
            maxArea = max(maxArea, largestRectangleInHistogram(heights));
        }

        return maxArea;
    }

private:
    int largestRectangleInHistogram(const vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        stack<int> st;
        int best = 0;

        for (int i = 0; i <= n; ++i) {
            int currHeight = (i == n) ? 0 : heights[i];

            while (!st.empty() && currHeight < heights[st.top()]) {
                int h = heights[st.top()];
                st.pop();
                int leftBoundary = st.empty() ? -1 : st.top();
                int width = i - leftBoundary - 1;
                best = max(best, h * width);
            }

            st.push(i);
        }

        return best;
    }
};