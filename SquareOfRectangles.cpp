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
        int l1, b1, l2, b2, l3, b3;
        std::cin >> l1 >> b1 >> l2 >> b2 >> l3 >> b3;
        if (l1 == b1 + b2 + b3 && l1 == l2 && l2 == l3)
        {
            printf("YES\n");
        }
        else if (b1 == l1 + l2 + l3 && b1 == b2 && b2 == b3)
        {
            printf("YES\n");
        }
        else if (l1 == b1 + b2 && b2 == b3 && l1 == l2 + l3)
        {
            printf("YES\n");
        }
        else if (b1 == l1 + l2 && l2 == l3 && b1 == b2 + b3)
        {
            printf("YES\n");
        }
        else
        {
            printf("NO\n");
        }
    }
}