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
        int n, st, en;
        std::cin >> n >> st >> en;
        std::unordered_map<int, std::vector<int>> edges;
        for (int i = 0; i < n - 1; i++)
        {
            int x;
            int y;
            std::cin >> x >> y;
            edges[x].push_back(y);
            edges[y].push_back(x);
        }
        std::queue<int> neighbors;
        neighbors.push(en);
        std::vector<int> ans;
        std::unordered_set<int> visited;
        while (neighbors.size() > 0)
        {
            int x = neighbors.size();
            for (int i = 0; i < x; i++)
            {
                int temp = neighbors.front();
                neighbors.pop();
                ans.push_back(temp);
                visited.insert(temp);
                for (int j = 0; j < edges[temp].size(); j++)
                {
                    if (visited.count(edges[temp][j]) == 0)
                    {
                        neighbors.push(edges[temp][j]);
                    }
                }
            }
        }
        std::reverse(ans.begin(), ans.end());
        for (const auto &element : ans)
        {
            printf("%d ", element);
        }
        printf("\n");
    }
}