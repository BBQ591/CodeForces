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

uint64_t recurse(std::vector<int> &freqs, std::vector<int> &parity, int index)
{
    // printf("%d\n", index);
    for (int i = 0; i < parity.size(); i++)
    {
        printf("%d ", parity[i]);
    }
    printf("\n");
    if (index == 26)
    {
        int even = 0;
        int odd = 0;
        for (int i = 0; i < 26; i++)
        {
            if (parity[i] == 1)
            {
                even += freqs[i];
            }
            else
            {
                odd += freqs[i];
            }
        }
        if (odd - even > 1 || odd - even < 0)
        {
            return 0;
        }
        uint64_t ans = 1;
        while (odd > 0 || even > 0)
        {
            if (even > 0)
            {
                ans *= even;
                even -= 1;
            }
            ans %= 998244353;
            if (odd > 0)
            {
                ans *= odd;
                odd -= 1;
            }
            ans %= 998244353;
            // printf("%d %d\n", even, odd);
        }
        return ans;
    }
    uint64_t ans = 0;
    parity[index] = 0;
    ans += recurse(freqs, parity, index + 1);
    ans %= 998244353;
    parity[index] = 1;
    ans += recurse(freqs, parity, index + 1);
    ans %= 998244353;
    return ans;
}

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        std::vector<int> freqs(26);
        for (int i = 0; i < 26; i++)
        {
            freqs[i] = 0;
        }
        for (int i = 0; i < 26; i++)
        {
            int x;
            std::cin >> x;
            freqs[i] += 1;
        }
        printf("HEREEEE\n");
        std::vector<int> parity(26);
        printf("%llu\n", recurse(freqs, parity, 0));
    }
}