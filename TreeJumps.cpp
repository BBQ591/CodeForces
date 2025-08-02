/*
                                1
                    2                       5
            3               4                   7
                        6


1+2+3*1+1*2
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
        std::unordered_map<int, std::vector<int>> nums;
        for (int i = 0; i < n - 1; i++)
        {
            int x;
            std::cin >> x;
            if (nums.count(x) == 0)
            {
                nums[x] = std::vector<int>();
            }
            nums[x].push_back(i + 2);
        }
        std::queue<int> bfs;
        bfs.push(1);
        uint64_t ans = 1;
        uint64_t layer = 0;
        uint64_t prevWays = 0;
        while (bfs.size() > 0)
        {
            uint64_t size = bfs.size();
            if (layer != 0 && size == 1)
            {
                break;
            }
            uint64_t currSize = 0;
            for (int i = 0; i < size; i++)
            {
                int popped = bfs.front();
                bfs.pop();
                // printf("POPPED: %d\n", popped);
                for (int j = 0; j < nums[popped].size(); j++)
                {
                    // printf("SIZE: %d\n", nums[popped].size());
                    // printf("%d\n", nums[popped][j]);
                    bfs.push(nums[popped][j]);
                }
                currSize += nums[popped].size();
            }
            if (layer != 0)
            {
                ans += prevWays * currSize;
                prevWays = prevWays * (currSize - 1) % 998244353;
            }
            else
            {
                ans += currSize;
                prevWays = currSize - 1;
                layer += 1;
            }
            // printf("CURRSIZE: %d\n", currSize);
            // printf("SIZE: %d\n", size);
            // printf("%d\n", bfs.size());
            // printf("LAYER: %d\n", layer);
            ans %= 998244353;
        }
        printf("%llu\n", ans);
    }
}