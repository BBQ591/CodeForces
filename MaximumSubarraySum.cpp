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
    int64_t t;
    std::cin >> t;
    while (t--)
    {
        int64_t N, K;
        std::cin >> N >> K;
        std::string line;
        std::cin >> line;
        std::vector<int64_t> bitString;
        for (char ch : line)
        {
            bitString.push_back(ch - '0'); // converts char '0'/'1' to int64_t 0/1
        }

        std::vector<int64_t> nums;
        int64_t index = -1;
        for (int64_t i = 0; i < N; i++)
        {
            int64_t x;
            std::cin >> x;
            if (bitString[i] == 0)
            {
                nums.push_back(-10000000000000);
                index = i;
            }
            else
            {
                nums.push_back(x);
            }
        }

        int64_t sum = 0;
        int64_t maxSum = INT64_MIN;
        for (int64_t i = 0; i < nums.size(); i++)
        {
            if (sum < 0)
            {
                sum = nums[i];
            }
            else
            {
                sum += nums[i];
            }
            if (sum > maxSum)
            {
                maxSum = sum;
            }
        }
        if (maxSum > K || (index == -1 && maxSum != K))
        {
            printf("NO\n");
            continue;
        }
        if (index == -1)
        {
            printf("YES\n");
            for (int64_t i = 0; i < nums.size(); i++)
            {
                printf("%lld ", nums[i]);
            }
            printf("\n");
            continue;
        }
        int64_t leftSum = 0;
        int64_t maxLeftSum = 0;
        for (int64_t i = index - 1; i >= 0; i--)
        {
            leftSum += nums[i];
            if (leftSum > maxLeftSum)
            {
                maxLeftSum = leftSum;
            }
        }
        int64_t rightSum = 0;
        int64_t maxRightSum = 0;
        for (int64_t i = index + 1; i < nums.size(); i++)
        {
            rightSum += nums[i];
            if (rightSum > maxRightSum)
            {
                maxRightSum = rightSum;
            }
        }
        nums[index] = K - maxLeftSum - maxRightSum;
        printf("YES\n");
        for (int i = 0; i < nums.size(); i++)
        {
            printf("%lld ", nums[i]);
        }
        printf("\n");
    }
}