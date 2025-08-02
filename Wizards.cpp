#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>
#include <string>

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int m;
        std::cin >> m;
        std::vector<int> nums(m);
        for (auto &x : nums)
        {
            std::cin >> x;
        }
        int pointer2;
        int ans = 0;
        int ovLeft = 1;
        int ovRight = 1;
        for (int i = 0; i < nums.size() - 1; i++)
        {
            int curr = 0;
            int maxCurr = 0;
            int left = i + 1;
            int right = i + 1;
            for (int j = i + 1; j < nums.size(); j++)
            {
                if (curr > maxCurr)
                {
                    right = j;
                    maxCurr = curr;
                }
                if (nums[j] > nums[i])
                {
                    curr -= 1;
                }
                else if (nums[j] < nums[i])
                {
                    curr += 1;
                }
            }
            if (curr > maxCurr)
            {
                right = nums.size();
                maxCurr = curr;
            }
            if (maxCurr > ans)
            {
                ovLeft = left;
                ovRight = right;
                ans = maxCurr;
            }
        }
        std::cout << ovLeft << " " << ovRight << std::endl;
    }
    return 0;
}