/*
never change a's
always change c -> a. Dont change c -> b if there is a c -> a later on
b: always go to a
go to c if there is no c behind it and there is a c->a operation after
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
#include <numeric>

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n, q;
        std::cin >> n >> q;
        std::vector<char> string;
        std::vector<std::pair<char, char>> opps;
        std::priority_queue<int, std::vector<int>, std::greater<int>> aIndex;
        std::priority_queue<int, std::vector<int>, std::greater<int>> bIndex;
        std::priority_queue<int, std::vector<int>, std::greater<int>> cIndex;
        std::queue<int> bToa;
        std::queue<int> cTob;
        std::queue<int> bToa;
        std::queue<int> cTob;
        std::queue<int> bToa;
        std::queue<int> bToc;
        std::queue<int> cToa;
        for (int i = 0; i < n; i++)
        {
            char x;
            std::cin >> x;
            string.push_back(x);
            if (x == 'a')
            {
                aIndex.push(i);
            }
            else if (x == 'b')
            {
                bIndex.push(i);
            }
            else
            {
                cIndex.push(i);
            }
        }
        for (int i = 0; i < q; i++)
        {
            char x, y;
            std::cin >> x;
            std::cin.ignore();
            std::cin >> y;
            opps.push_back({x, y});
            if (x == 'b' && y == 'a') {
                bToa.push(i);
            }
            if ()
        }
        for (auto c : string)
        {
            printf("%c", c);
        }
        printf("\n");
    }
}