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
  int64_t t;
  std::cin >> t;
  while (t--) {
    int64_t n;
    std::cin >> n;
    std::vector<int64_t> nums;
    for (int i = 0; i < n; i++) {
      int64_t x;
      std::cin >> x;
      nums.push_back(x);
    }
    std::vector<int64_t> dp;
    if (nums[0] > nums[1]) {
      dp.push_back(1);
      dp.push_back(3);
    } else {
      dp.push_back(1);
      dp.push_back(2);
    }
    for (int i = 2; i < n; i++) {
      if (nums[i - 2] > nums[i - 1] && nums[i - 1] < nums[i]) {
        // special case
        dp.push_back(dp[dp.size() - 2] + i - 1 + 2);
      } else {
        dp.push_back(dp[dp.size() - 1] + i + 1);
      }
    }
    int64_t ans = 0;
    for (auto el : dp) {
      ans += el;
      // printf("%d ", el);
    }
    // printf("\n");
    printf("%lld\n", ans);
  }
}
