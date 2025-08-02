/*
only primes allowed
sum of primes
suppose we have n elements. we want to delete enough elements such that p_1+p_2+p_3+...+p_x < sum(nums)
they all reduce to a unique prime when rounded down
5 5 5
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
#include <cmath>

void SieveOfEratosthenes(int n, std::vector<int> &primes)
{
    // Create a boolean array "prime[0..n]" and initialize
    // all entries it as true. A value in prime[i] will
    // finally be false if i is Not a prime, else true.
    std::vector<bool> prime(n + 1, true);

    for (int p = 2; p * p <= n; p++)
    {

        if (prime[p] == true)
        {

            // Update all multiples of p greater than or
            // equal to the square of it numbers which are
            // multiple of p and are less than p^2 are
            // already been marked.
            for (int i = p * p; i <= n; i += p)
                prime[i] = false;
        }
    }

    // Print all prime numbers
    for (int p = 2; p <= n; p++)
        if (prime[p])
        {
            primes.push_back(p);
        }
}

int main()
{
    int t;
    std::cin >> t;
    std::vector<int> primes;
    SieveOfEratosthenes(6 * std::pow(10, 6), primes);
    while (t--)
    {
        int n;
        std::cin >> n;
        std::vector<int> nums;
        for (int i = 0; i < n; i++)
        {
            int x;
            std::cin >> x;
            nums.push_back(x);
        }
        std::sort(nums.begin(), nums.end());
        int64_t sum = 0;
        for (int i = 0; i < nums.size(); i++)
        {
            sum += nums[i];
        }
        int64_t primeSum = 0;
        for (int i = 0; i < n; i++)
        {
            primeSum += primes[i];
        }
        int deleted = 0;
        while (sum < primeSum)
        {
            sum -= nums[deleted];
            primeSum -= primes[n - 1 - deleted];
            deleted += 1;
        }
        printf("%d\n", deleted);
    }
}