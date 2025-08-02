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

/*
5 4 3 1 2
5 1 2 4 3
2 4 5 1 3
2 1 3 4 5
*/

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n;
        std::cin >> n;
        std::vector<int> evenIndex;
        std::vector<int> oddIndex;
        for (int i = 0; i < n; i++)
        {
            int value;
            std::cin >> value;
            if (i % 2 == 0)
            {
                evenIndex.push_back(value);
            }
            else
            {
                oddIndex.push_back(value);
            }
        }
        std::sort(evenIndex.begin(), evenIndex.end());
        std::sort(oddIndex.begin(), oddIndex.end());
        int p1 = 0;
        int p2 = 0;
        while (p1 < evenIndex.size() || p2 < oddIndex.size())
        {
            if (p1 == p2)
            {
                printf("%d ", evenIndex[p1]);
                p1 += 1;
            }
            else
            {
                printf("%d ", oddIndex[p2]);
                p2 += 1;
            }
        }
        printf("\n");
    }
}