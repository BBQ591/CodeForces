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
        int n, m;
        std::cin >> n >> m;
        std::vector<int> nums1;
        std::vector<int> nums2;
        for (int i = 0; i < n; i++)
        {
            int x;
            std::cin >> x;
            nums1.push_back(x);
        }
        for (int i = 0; i < m; i++)
        {
            int x;
            std::cin >> x;
            nums2.push_back(x);
        }
        std::sort(nums1.begin(), nums1.end());
        std::sort(nums2.begin(), nums2.end());
        std::vector<uint64_t> sums1;
        std::vector<uint64_t> sums2;
        for (int i = 0; i < n / 2; i++)
        {
            sums1.push_back(nums1[nums1.size() - 1 - i] - nums1[i]);
        }
        for (int i = 0; i < m / 2; i++)
        {
            sums2.push_back(nums2[nums2.size() - 1 - i] - nums2[i]);
        }
        std::unordered_map<uint64_t, uint64_t> ans;
        uint64_t index1 = 0;
        uint64_t index2 = 0;
        uint64_t currSum = 0;
        while (true)
        {
            bool move1 = (index1 + 1) * 2 + index2 <= n;
            bool move2 = (index2 + 1) * 2 + index1 <= m;
            // printf("MOVE1: %d, MOVE2: %d\n", move1, move2);
            // printf("INDEX1: %d, INDEX2: %d\n", index1, index2);
            if (move1 && !move2)
            {
                // we need to subtract one from index1 and subtract from index2

                if ((m - index2 * 2 - index1) % 2 == 0)
                {
                    if (index2 == 0)
                    {
                        break;
                    }
                    index2 -= 1;

                    currSum -= sums2[index2];
                }
                currSum += sums1[index1];

                index1 += 1;
            }
            else if (move2 && !move1)
            {
                if ((n - index1 * 2 - index2) % 2 == 0)
                {
                    if (index1 == 0)
                    {
                        break;
                    }
                    index1 -= 1;
                    currSum -= sums1[index1];
                }
                currSum += sums2[index2];
                index2 += 1;
            }
            else if (move2 && move1)
            {
                if (sums1[index1] > sums2[index2])
                {
                    currSum += sums1[index1];

                    index1 += 1;
                }
                else
                {
                    currSum += sums2[index2];

                    index2 += 1;
                }
            }
            else
            {
                break;
            }
            ans[index1 + index2] = std::max(ans[index1 + index2], currSum);
        }
        std::vector<uint64_t> ans2;
        for (int i = 1; ans.count(i) > 0; i++)
        {
            ans2.push_back(ans[i]);
        }
        printf("%zu\n", ans2.size());
        for (uint64_t el : ans2)
        {
            printf("%llu ", el);
        }
        printf("\n");
    }
}