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
        int n, m;
        std::cin >> n >> m;
        std::vector<std::string> a(n);
        for (auto &i : a)
        {
            std::cin >> i;
        }
        std::vector<std::vector<std::string>> b(m, std::vector<std::string>(n));
        for (auto &ar : b)
        {
            for (auto &s : ar)
            {
                std::cin >> s;
            }
        }
        std::vector<bool> exists;
        std::vector<int> freqs(m);
        bool canHappen = true;
        for (int i = 0; i < a.size(); i++)
        {
            bool works = false;
            for (int j = 0; j < b.size(); j++)
            {
                if (b[j][i] == a[i])
                {
                    freqs[j] += 1;
                    works = true;
                }
            }
            if (canHappen && !works)
            {
                canHappen = false;
                break;
            }
        }
        if (!canHappen)
        {
            printf("-1\n");
            continue;
        }
        int maxAmount = INT32_MIN;
        for (int i = 0; i < m; i++)
        {
            maxAmount = std::max(maxAmount, freqs[i]);
        }
        printf("%d\n", n + 2 * (n - maxAmount));
    }
}