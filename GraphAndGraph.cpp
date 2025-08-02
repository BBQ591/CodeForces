// I DONT KNOW WHY THIS IS TOO SLOW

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
// Custom hash function for std::pair<int, int>
struct pair_hash
{
    std::size_t operator()(const std::pair<int, int> &p) const
    {
        // A simple combination: use boost-like hash combining
        return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 1);
    }
};
int main()
{
    auto cmp = [](const std::vector<int> &a, const std::vector<int> &b)
    {
        return a[0] > b[0]; // min-heap: smaller first element has higher priority
    };
    int t;
    std::cin >> t;
    while (t--)
    {
        int n, s1, s2;
        std::cin >> n >> s1 >> s2;
        int m1;
        std::cin >> m1;
        std::unordered_map<int, std::vector<int>> edges1;

        for (int i = 0; i < m1; i++)
        {
            int x, y;
            std::cin >> x >> y;
            edges1[x].push_back(y);
            edges1[y].push_back(x);
        }
        int m2;
        std::cin >> m2;
        std::unordered_map<int, std::vector<int>> edges2;
        for (int i = 0; i < m2; i++)
        {
            int x, y;
            std::cin >> x >> y;
            edges2[x].push_back(y);
            edges2[y].push_back(x);
        }
        std::priority_queue<std::vector<int>, std::vector<std::vector<int>>, decltype(cmp)> heap(cmp);
        std::set<std::pair<int, int>> visited;

        heap.push({0, s1, s2});
        std::vector<int> temp;
        bool found = false;

        while (heap.size() > 0 && !found)
        {
            temp = heap.top();
            heap.pop();
            if (visited.count({temp[1], temp[2]}) > 0)
            {
                continue;
            }
            visited.insert({temp[1], temp[2]});
            for (int point1 : edges1[temp[1]])
            {
                for (int point2 : edges2[temp[2]])
                {
                    heap.push({std::abs(point1 - point2) + temp[0], point1, point2});

                    if (temp[1] == temp[2] && point1 == point2)
                    {
                        found = true;
                        break;
                    }
                }
                if (found)
                {
                    break;
                }
            }
        }
        if (found)
        {
            printf("%d\n", temp[0]);
        }
        else
        {
            printf("-1\n");
        }
    }
}

2 1
00
2 1
01
2 1
10
2 1
11
3 1
000
3 2
000
3 3
000
3 1
001
3 2
001
3 3
001
3 1
010
3 2
010
3 3
010
3 1
011
3 2
011
3 3
011
3 1
100
3 2
100
3 3
100
3 1
101
3 2
101
3 3
101
3 1
110
3 2
110
3 3
110
3 1
111
3 2
111
3 3
111
4 1
0000
4 2
0000
4 3
0000
4 4
0000
4 5
0000
4 6
0000
4 1
0001
4 2
0001
4 3
0001
4 4
0001
4 5
0001
4 6
0001
4 1
0010
4 2
0010
4 3
0010
4 4
0010
4 5
0010
4 6
0010
4 1
0011
4 2
0011