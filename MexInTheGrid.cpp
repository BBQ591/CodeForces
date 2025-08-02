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

/*
8 5 4 12
6 0 1 13
7 2 3 14
9 10 11 15
*/

void printGrid(std::vector<std::vector<int>> &grid)
{
    // printf("GRID:\n");
    for (int i = 0; i < grid.size(); i++)
    {
        for (int j = 0; j < grid.size(); j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    // printf("\n");
}

void fill(std::vector<std::vector<int>> &grid, int size)
{
    // size will be the current size. we need to add one. starts from size of 0
    size += 1;
    if (size % 2 == 0)
    {
        std::pair<int, int> topRight;
        if (grid.size() % 2 == 0)
        {
            topRight = {grid.size() / 2 - 1 + size / 2, grid.size() / 2 - size / 2};
        }
        else
        {
            topRight = {grid.size() / 2 + size / 2, grid.size() / 2 - size / 2 + 1};
        }
        int placeNum = (size - 1) * (size - 1);
        for (int i = 0; i < size - 1; i++)
        {
            grid[topRight.second][topRight.first] = placeNum;
            topRight.second += 1;
            placeNum += 1;
        }
        for (int i = 0; i < size; i++)
        {
            grid[topRight.second][topRight.first] = placeNum;
            topRight.first -= 1;
            placeNum += 1;
        }
    }
    else
    {
        std::pair<int, int> topRight;
        if (grid.size() % 2 == 0)
        {
            topRight = {grid.size() / 2 - 1 + size / 2, grid.size() / 2 - (size / 2 + 1)};
        }
        else
        {
            topRight = {grid.size() / 2 + size / 2, grid.size() / 2 - size / 2};
        }
        // printf("FIRST PAIR: %d, SECOND PAIR: %d\n", topRight.first, topRight.second);

        int placeNum = (size - 1) * (size - 1);
        for (int i = 0; i < size - 1; i++)
        {
            grid[topRight.second][topRight.first] = placeNum;
            topRight.first -= 1;
            placeNum += 1;
        }
        for (int i = 0; i < size; i++)
        {
            // printf("FIRST: %d, SECOND: %d\n", topRight.first, topRight.second);

            grid[topRight.second][topRight.first] = placeNum;
            topRight.second += 1;
            placeNum += 1;
        }
    }
}

int main()
{
    int t;
    std::cin >> t;
    while (t--)
    {
        int n;
        std::cin >> n;
        std::vector<std::vector<int>> grid(n, std::vector<int>(n));
        for (int i = 0; i < n; i++)
        {
            // printGrid(grid);
            fill(grid, i);
        }
        printGrid(grid);
    }
}