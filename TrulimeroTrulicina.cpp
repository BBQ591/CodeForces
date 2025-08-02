/*
x,2x,3x,...,kx
x = n*m/k

each number has to appear x number of times

1 2 3 1
2 3 4 5
6 4 5 6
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

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n, m, k;
        std::cin >> n >> m >> k;
        std::vector<std::vector<int>> grid;
        std::set<int> positions;

        for (int i = 0; i < n; i++)
        {
            grid.push_back(std::vector<int>());
            for (int j = 0; j < m; j++)
            {
                grid[i].push_back(0);
                positions.insert(i * m + j);
            }
        }

        if (m % k == 0)
        {
            int rotate = 0;
            for (int position = 0; position < n * m; position++)
            {
                if (position % m == 0)
                {
                    rotate = (rotate + 1) % k;
                }
                grid[position / m][position % m] = ((position + rotate) % k) + 1;
            }
        }
        else
        {
            for (int position = 0; position < n * m; position++)
            {
                grid[position / m][position % m] = (position % k) + 1;
            }
        }

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    }
}