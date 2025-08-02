#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
int hello() {
  int x = 1;
  if (x > 0) {
    x++;
  }
  return 0;
}

int main() {
  int t;
  std::cin >> t;
  while (t--) {
    int n;
    std::cin >> n;
    std::vector<int> nums;
    for (int i = 0; i < n; i++) {
      int x;
      std::cin >> x;
      nums.push_back(x);
    }
    int zIndex = -1;
    int ans = 0;
    std::unordered_set<int> visited;
    int more = 0;
    for (int i = n - 1; i >= 0; i--) {
      if (nums[i] != 0) {
        ans += 1;
      } else {
        zIndex = i;
      }
    }
    if (zIndex == -1) {
      printf("%d\n", ans);
      continue;
    }
    for (int i = n - 1; i >= zIndex; i--) {
      visited.insert(nums[i]);
    }
    bool works = true;
    for (int i = zIndex - 1; i >= 0; i--) {
      while (visited.count(more) > 0) {
        more += 1;
      }
      if (nums[i] != 0 && nums[i] < more) {
        works = false;
        break;
      }
      visited.insert(nums[i]);
    }
    printf("%d\n", ans + works);
  }
}
