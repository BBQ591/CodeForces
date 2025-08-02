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
        int n;
        std::cin >> n;
        uint64_t num = 0;
        for (int i = 0; i < n; i++)
        {
            int x;
            std::cin >> x;
            num += std::pow(2, n - i);
        }
        printf("%d\n", num);
    }
}