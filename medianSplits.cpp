/*
7
-1 1 -1 -1 1 -1 1 -1
if >= 0, then median is less than or equal to k (good!). if < 0, then median is greater than k (BAD)

prefix sum: [-1, 0, -1, -2, -1, -2, -1, -2]
suffix sum: [-1, 0, -1, 0, -1, -2, -1, -2]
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
        int n, k;
        std::cin >> n >> k;
        std::vector<int> nums;
        for (int i = 0; i < n; i++)
        {
            int x;
            std::cin >> x;
            if (x > k)
            {
                nums.push_back(-1);
            }
            else
            {
                nums.push_back(1);
            }
        }
        int runningSum = 0;
        std::vector<int> prefixSum;
        for (int i = 0; i < nums.size() - 1; i++)
        {
            runningSum += nums[i];
            prefixSum.push_back(runningSum);
        }
        runningSum = 0;
        std::vector<int> suffixSum;
        for (int i = nums.size() - 1; i >= 1; i--)
        {
            runningSum += nums[i];
            suffixSum.push_back(runningSum);
        }

        // case 1. suffix and prefix have 2 numbers that are >= 0
        int smallestIndexPrefix = -1;
        for (int i = 0; i < prefixSum.size(); i++)
        {
            if (prefixSum[i] >= 0)
            {
                smallestIndexPrefix = i;
                break;
            }
        }
        int smallestIndexSuffix = -1;
        for (int i = 0; i < suffixSum.size(); i++)
        {
            if (suffixSum[i] >= 0)
            {
                smallestIndexSuffix = i;
                break;
            }
        }

        if (smallestIndexPrefix != -1 && smallestIndexSuffix != -1 && n - 1 - smallestIndexSuffix > smallestIndexPrefix + 1)
        {
            printf("YES\n");
            continue;
        }

        // case 2. prefix and middle are one
        std::vector<int> biggestPrefix;
        int maxPrefix = INT32_MIN;
        for (int i = prefixSum.size() - 1; i >= 1; i--)
        {
            if (maxPrefix < prefixSum[i])
            {
                maxPrefix = prefixSum[i];
            }
            biggestPrefix.push_back(maxPrefix);
        }
        // printf("PREFIX SUMS: ");
        // for (int i = 0; i < prefixSum.size(); i++)
        // {
        //     printf("%d ", prefixSum[i]);
        // }
        // printf("\n");
        // printf("MAX PREFIX SUMS: ");
        // for (int i = 0; i < biggestPrefix.size(); i++)
        // {
        //     printf("%d ", biggestPrefix[i]);
        // }
        // printf("\n");
        bool works = false;
        for (int i = 0; i < prefixSum.size() - 1; i++)
        {
            if (prefixSum[i] >= 0 && biggestPrefix[biggestPrefix.size() - 1 - i] - prefixSum[i] >= 0)
            {
                works = true;
                break;
            }
        }
        if (works)
        {
            printf("YES\n");
            continue;
        }

        // case 3. suffix and middle are one
        std::vector<int> biggestSuffix;
        int maxSuffix = INT32_MIN;
        for (int i = suffixSum.size() - 1; i >= 1; i--)
        {
            if (maxSuffix < suffixSum[i])
            {
                maxSuffix = suffixSum[i];
            }
            biggestSuffix.push_back(maxSuffix);
        }
        works = false;
        for (int i = 0; i < suffixSum.size() - 1; i++)
        {
            if (suffixSum[i] >= 0 && biggestSuffix[biggestSuffix.size() - 1 - i] - suffixSum[i] >= 0)
            {
                works = true;
                break;
            }
        }
        if (works)
        {
            printf("YES\n");
            continue;
        }
        printf("NO\n");
    }
}