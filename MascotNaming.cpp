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

int main()
{
    int n;
    std::cin >> n;
    std::vector<std::vector<char>> places;
    std::string input;
    for (int i = 0; i < n; i++)
    {
        std::cin >> input;
        std::vector<char> chars(input.begin(), input.end());
        places.push_back(chars);
    }
    std::cin >> input;
    std::vector<char> target(input.begin(), input.end());

    for (int i = 0; i < places.size(); i++)
    {
        int index = 0;
        for (int j = 0; j < places[i].size() && index < target.size(); j++)
        {
            if (places[i][j] == target[index])
            {
                index += 1;
            }
        }
        if (index == target.size())
        {
            printf("NO");
            return 0;
        }
    }
    printf("YES\n");
    std::vector<std::queue<char>> placesQueue;
    for (std::vector<char> temp : places)
    {
        placesQueue.push_back(std::queue<char>());
        for (char charTemp : temp)
        {
            placesQueue[placesQueue.size() - 1].push(charTemp);
        }
    }
    std::map<char, std::deque<std::queue<char> *>> starts;
    for (int i = 0; i < placesQueue.size(); i++)
    {
        starts[placesQueue[i].front()].push_front(&placesQueue[i]);
    }
    // for (auto &key : starts)
    // {
    //     printf("%c: ", key.first);
    //     for (auto &q : key.second)
    //     {
    //         printf("HELLO");
    //         printf("\t");
    //     }
    // }
    std::vector<char> ans;
    int index = 0;
    while (true)
    {
        bool done = true;
        for (auto &key : starts)
        {
            if (key.second.size() > 0)
            {
                done = false;
                break;
            }
        }
        if (done)
        {
            for (char x : ans)
            {
                printf("%c", x);
            }
            return 0;
        }
        bool diff = false;
        for (auto &key : starts)
        {
            if (key.first != target[index] && key.second.size() > 0)
            {
                diff = true;
                ans.push_back(key.first);
                int size = key.second.size();
                for (int z = 0; z < size; z++)
                {
                    (key.second.front())->pop();
                    if ((key.second.front())->size() > 0)
                    {
                        // printf("IN HERE?\n");
                        starts[(key.second.front())->front()].push_back(key.second.front());
                    }
                    key.second.pop_front();
                }
                break;
            }
        }
        // printf("DIFF: %d\n", diff);
        if (!diff)
        {
            ans.push_back(target[index]);
            int size = starts[target[index]].size();
            for (int z = 0; z < size; z++)
            {
                starts[target[index]].front()->pop();
                if (starts[target[index]].front()->size() > 0)
                {
                    starts[starts[target[index]].front()->front()].push_back(starts[target[index]].front());
                }
                starts[target[index]].pop_front();
            }
            index += 1;
        }
    }
}