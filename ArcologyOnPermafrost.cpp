/*
0 2 1 0 1 0 8 1
0 0 0 0 0 0 0 0
0 1 2 0 1 2 0 1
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
        int n, m, k;
        std::cin >> n >> m >> k;
        std::vector<int> nums;
        if (k >= n)
        {
            for (int i = 0; i < n; i++)
            {
                printf("0 ");
            }
            printf("\n");
        }
        else
        {
            for (int i = k; i < n; i++)
            {
                if (n / (i + 1) < m + 1)
                {
                    for (int j = 0; j < n; j++)
                    {
                        printf("%d ", j % i);
                    }
                    printf("\n");
                    break;
                }
            }
        }
    }
    return 0;
}