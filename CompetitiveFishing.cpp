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
    int n, k;
    std::cin >> n >> k;
    std::vector<char> nums;
    for (int i = 0; i < n; i++) {
      char x;
      std::cin >> x;
      nums.push_back(x);
    }
    //    if (passed == 50) {
    //      printf("K: %d\n", k);
    //      for (auto el : nums) {
    //        printf("%c ", el);
    //      }
    //      printf("\n");
    //    }

    std::vector<int> diffs;
    int diff = 0;

    for (int i = nums.size() - 1; i >= 1; i--) {
      if (nums[i] == '1') {
        diff += 1;
      } else {
        diff -= 1;
      }

      diffs.push_back(diff);
    }
    int ans;
    std::sort(diffs.begin(), diffs.end());

    for (int i = diffs.size() - 1; i >= 0; i--) {
      if (diffs[i] <= 0) {
        break;
      }
      k -= diffs[i];

      if (k <= 0) {
        ans = diffs.size() - i;
        break;
      }
    }

    if (k > 0) {
      printf("-1\n");
    } else {
      printf("%d\n", ans + 1);
    }
  }
}
