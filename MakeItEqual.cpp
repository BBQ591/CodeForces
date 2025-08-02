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

int64_t binary_search(int64_t lo, int64_t hi, std::vector<int64_t> &nums) {
  if (lo == hi) {
    return -1;
  }
  int64_t target = (lo + hi) / 2;
  int64_t index = 0;
  int64_t total_diff = 0;
  std::vector<int64_t> temp_nums = std::vector<int64_t>(nums);
  std::multiset<int64_t> sorted_nums;
  for (auto el : nums) {
    sorted_nums.insert(el);
  }
  int64_t moves = 0;
  // printf("TARGET: %lld\n", target);
  while (total_diff > 0 || *(--sorted_nums.end()) > target + 1) {
    // printf("TOTAL DIFF: %lld, END VAL: %lld, INDEX: %lld\n", total_diff,
    //           *(--sorted_nums.end()), index);
    auto it = sorted_nums.find(temp_nums[index]);

    sorted_nums.erase(it);

    temp_nums[index] += total_diff;
    int64_t temp_diff = std::max((int64_t)0, temp_nums[index] - target) / 2;
    // printf("TEMP DIFF: %d, NUM: %d, TARGET: %d\n", temp_diff,
    // temp_nums[index],
    //       target);
    total_diff = temp_diff;
    temp_nums[index] -= temp_diff * 2;
    sorted_nums.insert(temp_nums[index]);
    moves += temp_diff;
    index = (index + 1) % (temp_nums.size());
  }
  //  for (auto el : sorted_nums) {
  //    printf("%lld\n", el);
  //  }
  if (*(--sorted_nums.end()) == *(sorted_nums.begin())) {
    // works
    if (hi - lo <= 1) {
      return moves;
    }
    return binary_search(target, hi, nums);
  }
  return binary_search(lo, target, nums);
}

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
    printf("%lld\n", binary_search((int64_t)0, (int64_t)INT32_MAX, nums));
  }
}
