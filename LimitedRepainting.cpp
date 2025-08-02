/*
binary search
boolean tells us if we are painting
if painting and pen[curr] > mid and curr is red:
    painting = false
if not painting and pen[curr] > mid and curr is blue:
    painting = true
    segs += 1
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

bool works(int max, std::vector<int> &pens, std::vector<char> &colors, int maxOpps)
{
    bool painting = false;
    int opps = 0;
    for (int i = 0; i < pens.size(); i++)
    {
        // printf("PAINTING: %d\n", painting);
        // printf("PENS: %d\n", pens[i]);
        // printf("COLORS: %c\n", colors[i]);
        // printf("MAX: %d\n", max);
        if (painting == true && pens[i] > max && colors[i] == 'R')
        {
            painting = false;
        }
        if (!painting && pens[i] > max && colors[i] == 'B')
        {
            opps += 1;
            painting = true;
        }
    }
    // printf("OPPS: %d\n", opps);
    return opps <= maxOpps;
}

int binarySearch(int lo, int hi, std::vector<int> &pens, std::vector<char> &colors, int maxOpps)
{
    int mid = (lo + hi) / 2;
    // printf("MID: %d\n", mid);
    if (works(mid, pens, colors, maxOpps))
    {
        // printf("WORKED\n");
        if (hi - lo <= 1)
        {
            return lo;
        }
        return binarySearch(lo, mid, pens, colors, maxOpps);
    }
    else
    {
        // printf("DIDNT WORK\n");
        if (hi - lo <= 1)
        {
            return hi;
        }
        return binarySearch(mid + 1, hi, pens, colors, maxOpps);
    }
}

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n, k;
        std::cin >> n >> k;
        std::vector<char> colors;
        for (int i = 0; i < n; i++)
        {
            char x;
            std::cin >> x;
            colors.push_back(x);
        }
        std::vector<int> pens;
        int maxPen = INT32_MIN;
        for (int i = 0; i < n; i++)
        {
            int y;
            std::cin >> y;
            pens.push_back(y);
            maxPen = std::max(maxPen, y);
        }
        printf("%d\n", binarySearch(0, maxPen, pens, colors, k));
    }
}