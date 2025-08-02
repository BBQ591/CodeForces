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
sum of all subarrays of size p is equal to q
sum of all elements equals m
m-q * floor(n/p) = remainder sum
doesnt work if n%p == 0 and remainder sum != 0
*/

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n, m, p, q;
        std::cin >> n >> m >> p >> q;
        if (n % p == 0 && m - q * (n / p) != 0)
        {
            printf("NO\n");
        }
        else
        {
            printf("YES\n");
        }
    }
    return 0;
}