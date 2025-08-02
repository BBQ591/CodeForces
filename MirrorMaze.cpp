#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct PairHash {
  size_t operator()(const std::pair<int, int> &p) const {
    // Use a common hash combining method (boost-like)
    return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 1);
  }
};
struct Tuple4Hash {
  size_t operator()(const std::tuple<int, int, int, int> &t) const {
    size_t h1 = std::hash<int>()(std::get<0>(t));
    size_t h2 = std::hash<int>()(std::get<1>(t));
    size_t h3 = std::hash<int>()(std::get<2>(t));
    size_t h4 = std::hash<int>()(std::get<3>(t));

    // Combine the hashes
    return (((h1 ^ (h2 << 1)) ^ (h3 << 2)) ^ (h4 << 3));
  }
};

bool works(std::vector<std::vector<char>> &grid, int x_start, int y_start,
           std::pair<int, int> direction) {
  // printf("IN WORKDS\n");

  int num_mirrors = 0;
  for (int row = 0; row < grid.size(); row++) {
    for (int column = 0; column < grid[0].size(); column++) {
      num_mirrors += grid[row][column] == '\\' || grid[row][column] == '/';
    }
  }
  int x_prev = x_start;
  int y_prev = y_start;
  int x_curr = x_start;
  int y_curr = y_start;
  // printf("X START: %d, Y START: %d\n", x_curr, y_curr);

  std::unordered_map<std::pair<int, int>, std::pair<int, int>, PairHash>
      diff_map_1;

  diff_map_1[{0, 1}] = {1, 0};
  diff_map_1[{1, 0}] = {0, 1};
  diff_map_1[{-1, 0}] = {0, -1};
  diff_map_1[{0, -1}] = {-1, 0};
  std::unordered_map<std::pair<int, int>, std::pair<int, int>, PairHash>
      diff_map_2;
  diff_map_2[{0, 1}] = {-1, 0};
  diff_map_2[{1, 0}] = {0, -1};
  diff_map_2[{-1, 0}] = {0, 1};
  diff_map_2[{0, -1}] = {1, 0};
  x_curr += direction.second;
  y_curr += direction.first;

  std::unordered_set<std::tuple<int, int, int, int>, Tuple4Hash> visited;
  std::unordered_set<std::pair<int, int>, PairHash> visited_mirrors;
  // printf("BEFORE WHILE\n");
  while (visited.count({y_curr, x_curr, direction.second, direction.first}) ==
             0 &&
         x_curr >= 0 && x_curr < grid[0].size() && y_curr >= 0 &&
         y_curr < grid.size()) {
    // printf("X CURR: %d, Y CURR: %d\n", x_curr, y_curr);
    int x_diff = x_curr - x_prev;
    int y_diff = y_curr - y_prev;
    if (grid[y_curr][x_curr] == '\\') {
      visited.insert({y_curr, x_curr, direction.second, direction.first});
      direction = diff_map_1[{y_diff, x_diff}];
      visited_mirrors.insert({y_curr, x_curr});
    } else if (grid[y_curr][x_curr] == '/') {

      visited.insert({y_curr, x_curr, direction.second, direction.first});

      direction = diff_map_2[{y_diff, x_diff}];
      visited_mirrors.insert({y_curr, x_curr});
    }
    // printf("DIRECTION Y: %d, DIRECTION X: %d\n", direction.first,
    // direction.second);
    x_prev = x_curr;
    y_prev = y_curr;
    x_curr += direction.second;
    y_curr += direction.first;
  }
  if (x_start == -1 && y_start == 1) {
    // printf("THIS IS VISITED SIZE: %d\n", visited.size());
  }
  return visited_mirrors.size() == num_mirrors;
}

int main() {
  int R, C;
  std::cin >> R >> C;
  std::vector<std::vector<char>> grid;
  for (int i = 0; i < R; i++) {
    grid.push_back(std::vector<char>());
    for (int j = 0; j < C; j++) {
      char x;
      std::cin >> x;
      grid[i].push_back(x);
    }
  }
  // printf("AFTER GRID\n");
  std::vector<std::pair<int, int>> possible;
  std::vector<std::pair<int, int>> possible_directions;

  for (int i = 0; i < R; i++) {
    possible.push_back({i, -1});
    possible.push_back({i, grid[0].size()});
    possible_directions.push_back({0, 1});
    possible_directions.push_back({0, -1});
  }
  for (int i = 0; i < C; i++) {
    possible.push_back({-1, i});
    possible.push_back({grid.size(), i});
    possible_directions.push_back({1, 0});
    possible_directions.push_back({-1, 0});
  }
  std::vector<std::pair<int, int>> ans;
  for (int i = 0; i < possible.size(); i++) {
    if (works(grid, possible[i].second, possible[i].first,
              possible_directions[i])) {
      ans.push_back(possible[i]);
    }
  }
  printf("%d\n", ans.size());
  for (auto el : ans) {
    if (el.first < 0) {
      printf("N%d\n", el.second + 1);
    } else if (el.first >= grid.size()) {
      printf("S%d\n", el.second + 1);
    } else if (el.second < 0) {
      printf("W%d\n", el.first + 1);
    } else if (el.second >= grid[0].size()) {
      printf("E%d\n", el.first + 1);
    }
  }
}
