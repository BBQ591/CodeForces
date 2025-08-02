/*
2 bets
*/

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

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n;
        std::cin >> n;
        std::unordered_map<int, int> freqs;
        for (int i = 0; i < n; i++)
        {
            int x;
            std::cin >> x;
            if (freqs.count(x) == 0)
            {
                freqs[x] = 0;
            }
            freqs[x] += 1;
        }
        std::unordered_set<int> visited;
        bool worked = false;
        for (const auto &key : freqs)
        {
            if (freqs.count(key.first) > 0 && freqs[key.first] >= 4)
            {
                worked = true;
                printf("YES\n");
                break;
            }
            if (visited.count(key.first) > 0 || freqs[key.first] < 2)
            {
                continue;
            }
            visited.insert(key.first);

            int curr = key.first + 1;
            while (freqs.count(curr) > 0 && freqs[curr] == 1)
            {
                visited.insert(curr);
                curr += 1;
            }
            visited.insert(curr);
            if (freqs.count(curr) > 0 && freqs[curr] >= 2)
            {
                printf("YES\n");
                worked = true;
                break;
            }
        }
        if (!worked)
        {
            printf("NO\n");
        }
    }
}