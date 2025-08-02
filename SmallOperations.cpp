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

void reach(std::vector<uint64_t> &dp, uint64_t curr, uint64_t target, uint64_t k, std::vector<int> iterator)
{
    // printf("CURR: %d\n", curr);
    if (curr == target)
    {
        dp[curr - 1] = 0;
        return;
    }
    if (dp[curr - 1] > 0)
    {
        return;
    }
    uint64_t ans = UINT64_MAX;
    for (int i = 0; i < iterator.size(); i++)
    {
        if (curr * iterator[i] > target)
        {
            break;
        }
        if (curr * iterator[i] > target || target % (curr * iterator[i]) != 0)
        {
            continue;
        }
        reach(dp, curr * iterator[i], target, k, iterator);
        ans = std::min(ans, dp[curr * iterator[i] - 1]);
    }
    dp[curr - 1] = ans == UINT64_MAX ? UINT64_MAX : ans + 1;
}

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        uint64_t x, y, k;
        std::cin >> x >> y >> k;
        uint64_t gcd = std::gcd(x, y);
        uint64_t remaining = y / gcd;
        std::vector<uint64_t> dpMultiply = std::vector<uint64_t>(remaining);
        std::vector<int> iterator;
        for (int i = 2; i <= k; i++)
        {
            if (remaining % i == 0)
            {
                iterator.push_back(i);
            }
        }
        reach(dpMultiply, 1, remaining, k, iterator);
        // printf("%d\n", dpMultiply[0]);
        uint64_t newNum = remaining * x;
        uint64_t remaining2 = newNum / y;
        // printf("REMAINING2: %d\n", remaining2);
        std::vector<uint64_t> dpDivide = std::vector<uint64_t>(remaining2);
        std::vector<int> iterator2;
        for (int i = 2; i <= k; i++)
        {
            if (remaining2 % i == 0)
            {
                iterator2.push_back(i);
            }
        }
        reach(dpDivide, 1, remaining2, k, iterator2);
        // printf("%d\n", dpDivide[0]);
        // printf("%d\n", INT32_MIN);
        printf("%d\n", dpMultiply[0] == UINT64_MAX || dpDivide[0] == UINT64_MAX ? -1 : dpMultiply[0] + dpDivide[0]);
    }
}