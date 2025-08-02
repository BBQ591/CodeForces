/*
up then down is one. look at how many downs there are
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
        int n;
        std::cin >> n;
        std::vector<int> nums;
        nums.push_back(INT32_MIN);
        for (int i = 1; i < n + 1; i++)
        {
            int x;
            std::cin >> x;
            if (x != nums.back())
            {
                nums.push_back(x);
            }
        }
        nums.push_back(INT32_MIN);
        // 1 for up, 0 for down
        int ans = 0;
        for (int i = 1; i < nums.size() - 1; i++)
        {
            if (nums[i] > nums[i - 1] && nums[i] > nums[i + 1])
            {
                ans += 1;
            }
        }
        printf("%d\n", ans);
    }
}