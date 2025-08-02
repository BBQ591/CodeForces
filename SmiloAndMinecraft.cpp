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

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n, m, k;
        std::cin >> n >> m >> k;
        std::vector<std::vector<char>> grid;
        int gold = 0;
        for (int i = 0; i < n; i++)
        {
            grid.push_back(std::vector<char>());
            for (int j = 0; j < m; j++)
            {
                char x;
                std::cin >> x;
                grid[i].push_back(x);
                if (x == 'g')
                {
                    gold += 1;
                }
            }
        }
        int ans = INT32_MAX;
        for (int i = 0; i < n; i++)
        {
            int losing = 0;

            for (int y = std::max(0, i - k + 1); y < std::min(n, i + k); y++)
            {
                for (int x = 0; x < std::min(k, m); x++)
                {
                    if (grid[y][x] == 'g')
                    {
                        losing += 1;
                    }
                }
            }
            for (int j = 0; j < m; j++)
            {
                // printf("losing: %d, x: %d, y: %d\n", losing, j, i);
                if (grid[i][j] == '.')
                {
                    ans = std::min(ans, losing);
                }
                if (j - k + 1 >= 0)
                {
                    // getting rid of column j
                    for (int y = std::max(0, i - k + 1); y < std::min(n, i + k); y++)
                    {
                        if (grid[y][j - k + 1] == 'g')
                        {
                            losing -= 1;
                        }
                    }
                }
                if (j + k < m)
                {
                    for (int y = std::max(0, i - k + 1); y < std::min(n, i + k); y++)
                    {
                        if (grid[y][j + k] == 'g')
                        {
                            losing += 1;
                        }
                    }
                }
            }
        }
        printf("%d\n", gold - ans);
    }
}