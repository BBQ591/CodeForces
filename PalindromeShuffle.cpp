#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>
#include <string>
#include <unordered_set>
#include <set>
#include <cassert>
#include <cmath>

bool works(std::vector<int> &freqs)
{
    for (auto &element : freqs)
    {
        if (element > 0)
        {
            return false;
        }
    }
    return true;
}

int main()
{
    int t;
    std::cin >> t;
    std::cin.ignore();
    while (t--)
    {
        std::vector<char> chars;
        std::string line;
        std::getline(std::cin, line); // Reads the whole line including spaces
        for (char c : line)
        {
            chars.push_back(c);
        }
        std::vector<int> freqs(26);
        for (int i = 0; i < chars.size(); i++)
        {
            freqs[chars[i] - 'a'] += i < chars.size() / 2 ? 1 : -1;
        }
        bool isEqual = true;
        for (int i = 0; i < freqs.size(); i++)
        {
            if (freqs[i] != 0)
            {
                isEqual = false;
                break;
            }
        }
        int p1 = chars.size() / 2 - 1;
        for (int i = 0; i < chars.size() / 2; i++)
        {
            if (chars[i] != chars[chars.size() - 1 - i])
            {
                p1 = i;
                break;
            }
        }
        if (isEqual)
        {
            int p2 = chars.size() / 2 - 1;

            for (int i = chars.size() / 2 - 1; i >= p1; i--)
            {
                if (chars[i] != chars[chars.size() - 1 - i])
                {
                    p2 = i;
                    break;
                }
            }
            if (p2 == p1)
            {
                printf("0\n");
            }
            else
            {
                printf("%d\n", p2 - p1 + 1);
            }
        }
        else
        {
            int ans1 = INT32_MIN;
            int ans2 = INT32_MIN;
            std::vector<int> tempFreqs = std::vector<int>(freqs);
            for (int i = 0; i < freqs.size(); i++)
            {
                freqs[i] = std::max(0, -freqs[i]);
                freqs[i] = freqs[i] / 2;
            }
            for (int i = chars.size() / 2; i < chars.size(); i++)
            {
                freqs[chars[i] - 'a'] -= 1;
                if (works(freqs))
                {
                    ans1 = i - p1 + 1;
                    // printf("%d\n", i - p1 + 1);
                    break;
                }
            }

            for (int i = 0; i < tempFreqs.size(); i++)
            {
                tempFreqs[i] = std::max(0, tempFreqs[i]);
                tempFreqs[i] = tempFreqs[i] / 2;
            }
            for (int i = chars.size() / 2 - 1; i >= 0; i--)
            {
                tempFreqs[chars[i] - 'a'] -= 1;
                if (works(tempFreqs))
                {
                    ans2 = (chars.size() - 1 - p1) - i + 1;
                    // printf("%d\n", i - p1 + 1);
                    break;
                }
            }
            printf("%d\n", std::min(ans1, ans2));
        }
    }
}