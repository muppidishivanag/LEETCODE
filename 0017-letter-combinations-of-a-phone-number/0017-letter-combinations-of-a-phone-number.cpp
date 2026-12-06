#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) {
            return {};
        }

        static const vector<string> keypad = {
            "",     "",     "abc",  "def",  // 0, 1, 2, 3
            "ghi",  "jkl",  "mno",  "pqrs", // 4, 5, 6, 7
            "tuv",  "wxyz"                  // 8, 9
        };

        vector<string> result;
        string current;
        current.reserve(digits.size());

        backtrack(digits, 0, keypad, current, result);
        return result;
    }

private:
    void backtrack(const string& digits,
                   int index,
                   const vector<string>& keypad,
                   string& current,
                   vector<string>& result) {
        if (index == static_cast<int>(digits.size())) {
            result.push_back(current);
            return;
        }

        const string& letters = keypad[digits[index] - '0'];
        for (char c : letters) {
            current.push_back(c);
            backtrack(digits, index + 1, keypad, current, result);
            current.pop_back();
        }
    }
};