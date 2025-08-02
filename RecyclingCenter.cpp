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
  int64_t t;
  std::cin >> t;
  while (t--) {
    int64_t n, c;
    std::cin >> n >> c;
    std::vector<int64_t> nums;
    std::priority_queue<int64_t> less;
    int64_t popped = 0;
    int64_t destroyed = 0;
    for (int64_t i = 0; i < n; i++) {
      int64_t x;
      std::cin >> x;
      if (x <= c) {
        less.push(x);
      } else {
        popped += 1;
      }
    }
    int64_t rounds = 1;
    while (less.size() > 0) {
      while (less.size() > 0 && less.top() * rounds > c) {
        less.pop();
        popped += 1;
      }
      if (less.size() > 0) {
        less.pop();
      }
      rounds *= 2;
    }
    printf("%lld\n", popped);
  }
}
