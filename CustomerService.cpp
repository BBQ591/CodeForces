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
        std::vector<std::vector<int>> lines;
        for (int i = 0; i < n; i++)
        {
            lines.push_back(std::vector<int>());
            for (int j = 0; j < n; j++)
            {
                int x;
                std::cin >> x;
                lines[i].push_back(x);
            }
        }
        std::vector<int> potential;
        for (int i = 0; i < n; i++)
        {
            for (int j = n - 1; j >= 0; j--)
            {
                if (lines[i][j] != 1)
                {
                    potential.push_back(n - 1 - j);
                    break;
                }
                if (j == 0)
                {
                    potential.push_back(n);
                }
            }
        }
        std::sort(potential.begin(), potential.end());
        int ans = 0;
        for (int i = 0; i < n; i++)
        {
            if (potential[i] >= ans)
            {
                ans += 1;
            }
        }
        printf("%d\n", ans);
    }
}