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
        std::unordered_map<int, std::vector<int>> edges;
        std::multiset<std::pair<int, int>> sortedDegs;
        std::unordered_map<int, int> degs;
        for (int i = 0; i < n - 1; i++)
        {
            int x, y;
            std::cin >> x >> y;
            edges[x].push_back(y);
            edges[y].push_back(x);
            degs[x] += 1;
            degs[y] += 1;
        }
        for (auto &element : edges)
        {
            sortedDegs.insert({element.second.size(), element.first});
        }
        int ans = INT32_MIN;
        for (int i = 1; i < n + 1; i++)
        {
            int temp = degs[i];
            sortedDegs.erase({degs[i], i});
            std::priority_queue<std::pair<int, int>> out;
            for (auto &v : edges[i])
            {
                sortedDegs.erase({degs[v], v});
                out.push({degs[v] - 1, v});
            }
            temp += std::max(sortedDegs.size() > 0 ? (*sortedDegs.rbegin()).first : 0, out.top().first) - 1;
            ans = std::max(ans, temp);
            while (out.size() > 0)
            {
                sortedDegs.insert({out.top().first + 1, out.top().second});
                out.pop();
            }
            sortedDegs.insert({degs[i], i});
        }
        printf("%d\n", ans);
    }
}