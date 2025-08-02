/*
number of elements greater than it absolute value wise has to be >= n/2 if odd, n/2-1 if even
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
        std::vector<int> nums(n);
        for (int i = 0; i < n; i++)
        {
            std::cin >> nums[i];
        }
        int requiredElem;
        if (n % 2 == 0)
        {
            requiredElem = n / 2 - 1;
        }
        else
        {
            requiredElem = n / 2;
        }
        int numMore = 0;
        for (int i = 0; i < nums.size(); i++)
        {
            if (std::abs(nums[i]) > std::abs(nums[0]))
            {
                numMore += 1;
            }
        }
        if (numMore >= requiredElem)
        {
            printf("YES\n");
        }
        else
        {
            printf("NO\n");
        }
    }
}