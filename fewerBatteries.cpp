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

bool works(std::unordered_map<int, std::vector<std::pair<int, int>>> &edges, std::vector<int> &batteries, int64_t maxBatteries)
{
    std::vector<int64_t> dp = std::vector<int64_t>(batteries.size());
    for (int i = 0; i < dp.size(); i++)
    {
        dp[i] = -1;
    }
    dp[0] = 0;
    for (int i = 0; i < batteries.size(); i++)
    {
        if (dp[i] != -1)
        {
            for (int j = 0; edges.count(i + 1) > 0 && j < edges[i + 1].size(); j++)
            {
                int64_t availableBatteries = std::min(maxBatteries, (int64_t)batteries[i] + dp[i]);
                // printf("I: %d, available: %lld\n", i, availableBatteries);
                if (edges[i + 1][j].second <= availableBatteries)
                {
                    dp[edges[i + 1][j].first - 1] = availableBatteries;
                }
            }
        }
    }
    // printf("MAX BATTERIES: %lld, DP: ", maxBatteries);
    // for (int i = 0; i < batteries.size(); i++)
    // {
    //     printf("%lld ", dp[i]);
    // }
    // printf("\n");
    return dp[dp.size() - 1] != -1;
}

int64_t binary_search(int64_t lo, int64_t hi, std::unordered_map<int, std::vector<std::pair<int, int>>> &edges, std::vector<int> &batteries)
{
    int64_t mid = (lo + hi) / 2;
    if (works(edges, batteries, mid))
    {
        if (hi - lo <= 1)
        {
            return lo;
        }
        return binary_search(lo, mid, edges, batteries);
    }
    if (hi - lo <= 1)
    {
        return hi;
    }
    return binary_search(mid + 1, hi, edges, batteries);
}

int main()
{
    int t;
    std::cin >> t;
    // int passed = 0;
    while (t--)
    {
        // passed += 1;

        int N, K;
        std::cin >> N >> K;
        std::vector<int> batteries;
        for (int i = 0; i < N; i++)
        {
            int x;
            std::cin >> x;
            batteries.push_back(x);
        }
        std::unordered_map<int, std::vector<std::pair<int, int>>> edges;
        for (int i = 0; i < K; i++)
        {
            int s, t, w;
            std::cin >> s >> t >> w;
            edges[s].push_back(std::pair<int, int>(t, w));
        }
        int64_t ans = binary_search(0, std::pow(10, 9) + 1, edges, batteries);
        printf("%lld\n", ans == std::pow(10, 9) + 1 ? -1 : ans);
    }
}