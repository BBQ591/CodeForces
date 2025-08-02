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
#include <numeric>

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n, m, l;
        std::cin >> n >> m >> l;
        std::vector<int> a;
        int smallestOdd = INT32_MAX;
        int sum = 0;
        for (int i = 0; i < l; i++)
        {
            int x;
            std::cin >> x;
            a.push_back(x);
            if (x % 2 == 1)
            {
                smallestOdd = std::min(smallestOdd, x);
            }
            sum += x;
        }
        std::unordered_map<int, std::vector<int>> edges;
        for (int i = 0; i < m; i++)
        {
            int x, y;
            std::cin >> x >> y;
            edges[x].push_back(y);
            edges[y].push_back(x);
        }
        std::vector<std::vector<int>> dp = std::vector<std::vector<int>>(2, std::vector<int>(n, 0));
        for (int i = 0; i < n; i++)
        {
            dp[0][i] = INT32_MAX;
            dp[1][i] = INT32_MAX;
        }
        std::queue<int> neighbors;
        neighbors.push(1);
        // 0 is even, 1 is odd
        int dist = 0;
        while (neighbors.size())
        {
            int size = neighbors.size();
            for (int i = 0; i < size; i++)
            {
                int curr = neighbors.front();
                neighbors.pop();
                if (dp[dist % 2][curr - 1] == INT32_MAX)
                {
                    dp[dist % 2][curr - 1] = dist;
                    for (int j = 0; j < edges[curr].size(); j++)
                    {
                        neighbors.push(edges[curr][j]);
                    }
                }
            }
            dist += 1;
        }
        // for (int i = 0; i < n; i++)
        // {
        //     printf("%d ", dp[0][i]);
        // }
        // printf("\n");
        // for (int i = 0; i < n; i++)
        // {
        //     printf("%d ", dp[1][i]);
        // }
        // printf("\n");
        for (int i = 0; i < n; i++)
        {
            if (dp[sum % 2][i] <= sum || dp[!(sum % 2)][i] <= sum - smallestOdd)
            {
                printf("1");
            }
            else
            {
                printf("0");
            }
        }
        printf("\n");
    }
}