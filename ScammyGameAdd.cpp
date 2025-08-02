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
// false means left. true means right
bool first(std::vector<std::vector<char>> &values, std::vector<std::vector<int>> &nums, int index)
{
    for (int i = index; i < values.size(); i++)
    {
        if (values[i][0] == 'x' && values[i][1] == 'x')
        {
            // both multiplcation
            if (nums[i][0] < nums[i][1])
            {
                return true;
            }
            else if (nums[i][0] > nums[i][1])
            {
                return false;
            }
            else
            {
                continue;
            }
        }
        else if (values[i][0] == 'x')
        {
            return false;
        }
        else if (values[i][1] == 'x')
        {
            return true;
        }
    }
    return false;
}

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n;
        std::cin >> n;
        std::vector<std::vector<char>> values;
        std::vector<std::vector<int>> nums;
        for (int i = 0; i < n; i++)
        {
            std::vector<char> curr = std::vector<char>();
            std::vector<int> currNum = std::vector<int>();
            for (int j = 0; j < 4; j++)
            {
                if (j % 2 == 0)
                {
                    char x;
                    std::cin >> x;
                    curr.push_back(x);
                }
                else
                {
                    int x;
                    std::cin >> x;
                    currNum.push_back(x);
                }
            }
            values.push_back(curr);
            nums.push_back(currNum);
        }
        // for (int i = 0; i < values.size(); i++)
        // {
        //     printf("%c %c %c %c\n", values[i][0], values[i][1], values[i][2], values[i][3]);
        // }
        uint64_t left = 1;
        uint64_t right = 1;
        uint64_t prev = 0;
        for (int i = 0; i < values.size(); i++)
        {
            if (first(values, nums, i))
            {
                right += prev;
            }
            else
            {
                left += prev;
            }
            prev = 0;
            if (values[i][0] == 'x')
            {
                prev += left * (nums[i][0] - 1);
            }
            else
            {
                prev += nums[i][0];
            }
            if (values[i][1] == 'x')
            {
                prev += right * (nums[i][1] - 1);
            }
            else
            {
                prev += nums[i][1];
            }
            // printf("RIGHT: %llu, LEFT: %llu\n", right, left);
        }
        printf("%llu\n", left + right + prev);
    }
}