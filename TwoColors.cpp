/*
binary search to find number of numbers that can be paired
2*(p1+p2 - total) = number of ways to paint
nlog(n)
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

int binarySearch(int lo, int hi, int target, std::vector<int> &distances)
{
    int mid = (lo + hi) / 2;
    if (distances[mid] >= target)
    {
        if (hi - lo <= 1)
        {
            return lo;
        }
        return binarySearch(lo, mid, target, distances);
    }
    else
    {
        if (hi - lo <= 1)
        {
            return hi;
        }
        return binarySearch(mid + 1, hi, target, distances);
    }
}

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n, k;
        std::cin >> n >> k;
        std::vector<int> distances;
        for (int i = 0; i < k; i++)
        {
            int x;
            std::cin >> x;
            x = std::min(x, n - 1);
            distances.push_back(x);
        }
        std::sort(distances.begin(), distances.end());
        // for (int i = 0; i < k; i++)
        // {
        //     printf("%d ", distances[i]);
        // }
        // printf("\n");
        // int halfway = -1;
        // for (int i = 0; i < distances.size(); i++)
        // {
        //     if (distances[i] > n / 2)
        //     {
        //         halfway = i;
        //         break;
        //     }
        // }
        std::vector<int64_t> sums;
        int64_t currSum = 0;
        for (int i = distances.size() - 1; i >= 0; i--)
        {
            currSum += distances[i];
            sums.push_back(currSum);
            // printf("%d ", currSum);
        }
        // printf("\n");

        int64_t ans = 0;
        for (int i = 0; i < distances.size() - 1; i++)
        {
            // printf("I: %d\n", i);
            int index = binarySearch(0, distances.size() - 1, n - distances[i], distances);
            if (index <= i)
            {
                index = i + 1;
            }
            if (distances[i] + distances[index] < n)
            {
                continue;
            }

            // printf("INDEX: %d\n", index);
            int64_t pairs = sums.size() - 1 - index;
            // printf("PAIRS: %d\n", pairs);
            int64_t sum = sums[pairs];
            ans += 2 * (sum + (pairs + 1) * distances[i] - (pairs + 1) * n + 1 * (pairs + 1));
            // printf("SUM: %d\n\n", 2 * (sum + (pairs + 1) * distances[i] - (pairs + 1) * n + 1 * (pairs + 1)));
        }
        printf("%lld\n", ans);
    }
}