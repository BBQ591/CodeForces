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

bool findValid(int x, std::vector<int> &nums, int numSubarrays)
{
    std::unordered_set<int> seenNums = std::unordered_set<int>();
    int pointer = 0;
    int ans = 0;
    while (pointer < nums.size())
    {
        int lowest = 0;
        while (lowest < x + 1 && pointer < nums.size())
        {
            // std::cout << "pointer: " << pointer << std::endl;
            // std::cout << "seenNums size: " << seenNums.size() << std::endl;
            (seenNums).insert(nums[pointer]);
            while (seenNums.count(lowest) > 0)
            {
                seenNums.erase(lowest);
                lowest += 1;
            }
            pointer += 1;
        }
        // std::cout << "LOWEST: " << lowest << " and X: " << x << std::endl;
        if (lowest >= x + 1)
        {
            ans += 1;
            seenNums = std::unordered_set<int>();
        }
    }
    // std::cout << "ans: " << ans << std::endl;
    return ans >= numSubarrays;
}

int binary_search(int lo, int hi, std::vector<int> &nums, int K)
{
    // if (lo >= hi)
    // {
    //     return lo;
    // }
    // std::cout << "lo: " << lo << "hi: " << hi << std::endl;
    int mid = lo + (hi - lo) / 2;
    if (findValid(mid, nums, K))
    {
        if (hi - lo <= 1)
        {
            return hi;
        }
        return binary_search(mid + 1, hi, nums, K);
    }
    else
    {
        if (hi - lo <= 1)
        {
            return lo;
        }
        return binary_search(lo, mid, nums, K);
    }
}

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int N, K;
        std::cin >> N >> K;
        std::vector<int> nums(N);
        for (int i = 0; i < N; i++)
        {
            std::cin >> nums[i];
        }
        std::cout << binary_search(0, nums.size(), nums, K) << std::endl;
    }
    return 0;
}