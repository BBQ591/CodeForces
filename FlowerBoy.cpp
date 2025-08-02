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
3 5 2 3 3 5 8 1 2
4 6 2 4 6
*/

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n, m;
        std::cin >> n >> m;
        std::vector<int> beauty;
        std::vector<int> minBeauty;
        for (int i = 0; i < n; i++)
        {
            int x;
            std::cin >> x;
            beauty.push_back(x);
        }
        for (int i = 0; i < m; i++)
        {
            int x;
            std::cin >> x;
            minBeauty.push_back(x);
        }
        int pointer1 = 0;
        // int rlIndice = 0;
        std::stack<int> rlIndice;
        int mainPointer = 0;
        for (int i = beauty.size() - 1; i >= 0; i--)
        {
            if ((int)(minBeauty.size() - 1) >= rlIndice.size() && beauty[i] >= minBeauty[minBeauty.size() - 1 - rlIndice.size()])
            {
                // printf("INDICE: %d\n", i);
                rlIndice.push(i);
            }
        }
        // printf("%d\n", rlIndice.size());

        int ans = INT32_MAX;
        if (rlIndice.size() >= minBeauty.size() - 1)
        {
            ans = minBeauty[0];
            if (rlIndice.size() == minBeauty.size())
            {
                printf("0\n");
                continue;
            }
        }
        while (mainPointer < beauty.size())
        {
            // printf("MAIN POINTER: %d, POINTER1: %d, rlINDICE: %d\n", mainPointer, pointer1, rlIndice.size());
            if (beauty[mainPointer] >= minBeauty[pointer1])
            {
                pointer1 += 1;
            }
            if (rlIndice.size() > 0 && mainPointer == rlIndice.top())
            {
                rlIndice.pop();
            }
            if (rlIndice.size() + pointer1 == minBeauty.size() - 1)
            {
                ans = std::min(ans, minBeauty[pointer1]);
            }
            mainPointer += 1;
        }
        printf("%d\n", ans == INT32_MAX ? -1 : ans);
    }
}