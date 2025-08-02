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

struct pair_hash
{
    std::size_t operator()(const std::pair<int, int> &p) const noexcept
    {
        return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 1);
    }
};

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n;
        std::cin >> n;

        std::vector<int> a(n);
        for (int i = 0; i < n; i++)
        {
            std::cin >> a[i];
        }

        std::vector<int> b(n);
        for (int i = 0; i < n; i++)
        {
            std::cin >> b[i];
        }

        // keep track of where each pair is in the list. suppose it is in the format of (a_i, b_i)
        std::unordered_map<std::pair<int, int>, std::unordered_set<int>, pair_hash> positions;
        std::vector<std::pair<int, int>> ordered_positions;
        for (int i = 0; i < n; i++)
        {
            positions[{a[i], b[i]}].insert(i);
            ordered_positions.push_back({a[i], b[i]});
        }
        // printf("%d\n", n);
        std::vector<std::pair<int, int>> printer;
        // TODO: FIXME. WE NEED TO ADD IF N%2==1
        bool works = true;

        if (n % 2 == 1)
        {
            for (int i = 0; i < n; i++)
            {
                if (ordered_positions[i].first == ordered_positions[i].second)
                {
                    positions[ordered_positions[i]].erase(i);
                    positions[ordered_positions[n / 2]].insert(i);
                    positions[ordered_positions[n / 2]].erase(n / 2);
                    ordered_positions[i] = ordered_positions[n / 2];
                    printer.push_back({i, n / 2});
                    break;
                }
                if (i == n - 1)
                {
                    works = false;
                }
            }
        }
        for (int i = 0; i < n / 2 && works; i++)
        {
            // printf("VECTOR: ");
            // for (int i = 0; i < ordered_positions.size(); i++)
            // {
            //     printf("%d %d | ", ordered_positions[i].first, ordered_positions[i].second);
            // }
            // printf("\n");
            positions[ordered_positions[i]].erase(i);
            int first = ordered_positions[i].first;
            int second = ordered_positions[i].second;

            if (positions[{second, first}].size() == 0)
            {
                works = false;
                break;
            }
            int element = *positions[{second, first}].begin();
            positions[ordered_positions[n - 1 - i]].erase(n - 1 - i);
            positions[ordered_positions[n - 1 - i]].insert(element);
            positions[{second, first}].erase(element);
            ordered_positions[element] = ordered_positions[n - 1 - i];
            printer.push_back({n - i - 1, element});
        }
        // printf("VECTOR: ");
        // for (int i = 0; i < ordered_positions.size(); i++)
        // {
        //     printf("%d %d | ", ordered_positions[i].first, ordered_positions[i].second);
        // }
        // printf("\n");
        if (!works)
        {
            printf("-1\n");
            continue;
        }
        int count = 0;
        for (int i = 0; i < printer.size(); i++)
        {
            if (printer[i].first != printer[i].second)
            {
                count += 1;
            }
        }
        printf("%d\n", count);
        for (int i = 0; i < printer.size(); i++)
        {

            if (printer[i].first != printer[i].second)
            {
                printf("%d %d\n", printer[i].first + 1, printer[i].second + 1);
            }
        }
    }
    return 0;
}