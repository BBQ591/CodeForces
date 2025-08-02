/*
ans = 0
significantNum = 1
while (x, y > 0) {
    if (x%2 && y % 2 == 1) {
        x += 2;
        y += 2;
        ans += significantNum;
    }
    significantNum *= 2
    x >> 1;
    y >> 1;
}


11
10

100
011

10
01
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

std::vector<int>* fillDP(int index, std::vector<std::vector<int>> &dp, int x, int y) {
    if (x >> index == 0 && y >> index == 0) {
        dp.push_back({0,0});
        return;
    }

}

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int x, y;
        std::cin >> x >> y;
    }
    return 0;
}