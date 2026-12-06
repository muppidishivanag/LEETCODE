#include <array>
#include <string>

using namespace std;

class Solution {
public:
    string removeDuplicateLetters(string s) {
        array<int, 26> lastIndex{};
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            lastIndex[s[i] - 'a'] = i;
        }

        array<bool, 26> inStack{};
        string result; // Acts as a stack of characters

        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            char ch = s[i];
            int idx = ch - 'a';

            if (inStack[idx]) {
                continue;
            }

            while (!result.empty() && result.back() > ch && lastIndex[result.back() - 'a'] > i) {
                inStack[result.back() - 'a'] = false;
                result.pop_back();
            }

            result.push_back(ch);
            inStack[idx] = true;
        }

        return result;
    }
};