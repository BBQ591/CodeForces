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
        int n, s;
        std::cin >> n >> s;
        int ans = 0;
        for (int i = 0; i < n; i++)
        {
            int dx, dy, x, y;
            std::cin >> dx >> dy >> x >> y;
            if (dx == 1 && dy == 1 && x == y)
            {
                ans += 1;
            }
            else if (dx == 1 && dy == -1 && s - x == y)
            {
                ans += 1;
            }
            else if (dx == -1 && dy == 1 && s - x == y)
            {
                ans += 1;
            }
            else if (dx == -1 && dy == -1 && x == y)
            {
                ans += 1;
            }
        }
        printf("%d\n", ans);
    }
}