#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        vector<string> result;
        int n = static_cast<int>(words.size());
        int i = 0;

        while (i < n) {
            int j = i;
            int lineWordChars = 0;

            // Greedily fit words[i..j-1] into the current line
            while (j < n) {
                int addedChars = static_cast<int>(words[j].size());
                int minSpacesBetween = j - i; // spaces needed if words[j] is included
                if (lineWordChars + addedChars + minSpacesBetween > maxWidth) {
                    break;
                }
                lineWordChars += addedChars;
                ++j;
            }

            int numWords = j - i;
            int gaps = numWords - 1;
            int totalSpaces = maxWidth - lineWordChars;

            string line;
            line.reserve(maxWidth);

            // Last line or single-word line: left-justified
            if (j == n || numWords == 1) {
                for (int k = i; k < j; ++k) {
                    if (k > i) {
                        line.push_back(' ');
                    }
                    line += words[k];
                }
                line.append(maxWidth - static_cast<int>(line.size()), ' ');
            } else {
                int baseSpaces = totalSpaces / gaps;
                int extraSpaces = totalSpaces % gaps;

                for (int k = i; k < j; ++k) {
                    line += words[k];
                    if (k < j - 1) {
                        int slotIndex = k - i;
                        int spacesHere = baseSpaces + (slotIndex < extraSpaces ? 1 : 0);
                        line.append(spacesHere, ' ');
                    }
                }
            }

            result.push_back(move(line));
            i = j;
        }

        return result;
    }
};