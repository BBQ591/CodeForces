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
        uint64_t n, m;
        std::cin >> n >> m;
        uint64_t checking = n;
        uint64_t currSum = n;
        std::vector<uint64_t> nums;
        if (currSum > m)
        {
            printf("-1\n");
            continue;
        }
        std::stack<uint64_t> notPlaced;
        for (uint64_t i = n; i >= 2; i--)
        {
            if (currSum + i - 1 < m)
            {
                nums.push_back(i);
                currSum -= 1;
                currSum += i;
            }
            else if (currSum + i - 1 == m)
            {
                nums.push_back(i);
                currSum = m;
                break;
            }
            else
            {
                notPlaced.push(i);
            }
        }
        if (currSum < m)
        {
            printf("-1\n");
            continue;
        }
        int prev;
        if (!nums.empty())
        {
            prev = nums[nums.size() - 1];
        }
        else
        {
            prev = 2;
        }
        nums.push_back(1);
        while (notPlaced.size())
        {
            nums.push_back(notPlaced.top());
            notPlaced.pop();
        }
        for (uint64_t j = prev - 1; j > 1; j--)
        {
            nums.push_back(j);
        }
        printf("%llu\n", nums[0]);
        for (int i = 1; i < nums.size(); i++)
        {
            printf("%llu %llu\n", nums[i - 1], nums[i]);
        }
    }
}