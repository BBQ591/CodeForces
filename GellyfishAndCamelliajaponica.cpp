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

int main() {
  int t;
  std::cin >> t;
  while (t--) {
    int n, q;
    std::cin >> n >> q;
    // curr_number (guaranteed, initial), bottom of range
    std::vector<std::pair<int, int>> vals;
    for (int i = 0; i < n; i++) {
      int x;
      std::cin >> x;
      vals.push_back({x, -1});
    }
    std::vector<std::vector<int>> queries;
    for (int i = 0; i < q; i++) {
      int x, y, z;
      std::cin >> x >> y >> z;
      queries.push_back({x, y, z});
    }
    std::reverse(queries.begin(), queries.end());
    bool works = true;
    for (auto query : queries) {
      if (query[2] == query[1] || query[2] == query[0]) {

      } else {
        bool is_range = vals[query[2]].first == -1;
        if (is_range) {
        }
        if (vals[query[2]] != std::min(vals[query[1]], vals[query[0]])) {
          works = false;
          break;
        }
      }
    }
  }
}
