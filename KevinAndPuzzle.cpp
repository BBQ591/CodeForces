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
        std::vector<int> liars;
        for (int i = 0; i < n; i++)
        {
            int x;
            std::cin >> x;
            liars.push_back(x);
        }
        std::vector<std::vector<int>> dp = std::vector<std::vector<int>>(2, std::vector<int>(n, 0));
        dp[0][0] = 1;
        dp[1][0] = liars[0] == 0;
        for (int i = 1; i < liars.size(); i++)
        {
            dp[0][i] += dp[1][i - 1];
            if ((i < 2 && liars[i] == 1) || (i >= 2 && liars[i - 2] + 1 == liars[i]))
            {
                dp[1][i] += dp[0][i - 1];
            }
            if (liars[i - 1] == liars[i])
            {
                dp[1][i] += dp[1][i - 1];
            }
            dp[0][i] %= 998244353;
            dp[1][i] %= 998244353;
        }
        // for (int i = 0; i < dp[0].size(); i++)
        // {
        //     printf("%d ", dp[0][i]);
        // }
        // printf("\n");
        // for (int i = 0; i < dp[0].size(); i++)
        // {
        //     printf("%d ", dp[1][i]);
        // }
        // printf("\n");
        printf("%d\n", (dp[0][dp[0].size() - 1] + dp[1][dp[1].size() - 1]) % 998244353);
    }
}