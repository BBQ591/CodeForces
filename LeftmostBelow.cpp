#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main() {
  int t;
  std::cin >> t;
  while (t--) {
    int n;
    std::cin >> n;
    std::vector<int64_t> nums;
    for (int i = 0; i < n; i++) {
      int64_t x;
      std::cin >> x;
      nums.push_back(x);
    }
    int64_t curr_min = INT32_MAX;
    bool ans = true;
    for (int i = 0; i < n; i++) {
      if (curr_min + curr_min - 1 < nums[i]) {
        ans = false;
        break;
      }
      curr_min = std::min(curr_min, nums[i]);
    }
    printf(ans ? "YES\n" : "NO\n");
  }
}
