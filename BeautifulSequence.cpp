/*
3 2 1 2 2 1 3
left most cant be a 3
right most cant be a 1
if left most is 2, then middle elements must be 3s. this is not possible
if right most element is 2, then middle elements must be 1s. Not possible
1...2222...3
if this is the case, then all middle elements have to be 2
for every pair of 1 and 3, its 2^(number of 2s between the indices)
at least 1 "2" between each pair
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
        std::vector<int> nums;
        for (int i = 0; i < n; i++)
        {
            int x;
            std::cin >> x;
            nums.push_back(x);
        }
        uint64_t ones = 0;
        uint64_t ans = 0;
        uint64_t sum = 0;
        uint64_t unpairedOnes = 0;
        for (int i = 0; i < nums.size(); i++)
        {
            if (nums[i] == 1)
            {
                ones += 1;
                unpairedOnes += 1;
            }
            else if (nums[i] == 3)
            {

                uint64_t x = (ones - unpairedOnes) % 998244353; // how many 1s already “paired”
                uint64_t y = (sum + 998244353 - x) % 998244353; // (sum - x) mod MOD, but never negative
                ans = (ans + y) % 998244353;
            }
            else
            {
                sum = (sum * 2 + unpairedOnes * 2) % 998244353;
                unpairedOnes = 0;
            }
        }
        printf("%llu\n", ans);
    }
}