#include <algorithm>
#include <array>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = static_cast<int>(board.size());
        int n = static_cast<int>(board[0].size());
        int k = static_cast<int>(word.size());

        if (k > m * n) {
            return false;
        }

        // Count ASCII frequencies across the board
        array<int, 128> boardFreq{};
        for (const auto& row : board) {
            for (char c : row) {
                ++boardFreq[static_cast<unsigned char>(c)];
            }
        }

        // Verify board has enough of every character required by word
        array<int, 128> wordFreq{};
        for (char c : word) {
            unsigned char uc = static_cast<unsigned char>(c);
            ++wordFreq[uc];
            if (wordFreq[uc] > boardFreq[uc]) {
                return false;
            }
        }

        // Start from the less frequent end of word to reduce branching
        if (boardFreq[static_cast<unsigned char>(word.back())] <
            boardFreq[static_cast<unsigned char>(word.front())]) {
            reverse(word.begin(), word.end());
        }

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (board[r][c] == word[0] && dfs(board, word, r, c, 0)) {
                    return true;
                }
            }
        }

        return false;
    }

private:
    bool dfs(vector<vector<char>>& board, const string& word, int r, int c, int idx) {
        if (idx == static_cast<int>(word.size()) - 1) {
            return true;
        }

        char saved = board[r][c];
        board[r][c] = '#'; // Mark cell as visited on current path

        static constexpr int dr[4] = {-1, 1, 0, 0};
        static constexpr int dc[4] = {0, 0, -1, 1};

        for (int dir = 0; dir < 4; ++dir) {
            int nr = r + dr[dir];
            int nc = c + dc[dir];
            if (nr >= 0 && nr < static_cast<int>(board.size()) &&
                nc >= 0 && nc < static_cast<int>(board[0].size()) &&
                board[nr][nc] == word[idx + 1]) {
                if (dfs(board, word, nr, nc, idx + 1)) {
                    board[r][c] = saved;
                    return true;
                }
            }
        }

        board[r][c] = saved; // Restore cell when backtracking
        return false;
    }
};