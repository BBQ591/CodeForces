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

int check_broken(std::deque<int> &nums) {
  if (nums.size() < 5) {
    return 0;
  }
  if (nums[nums.size() - 1] > nums[nums.size() - 2] &&
      nums[nums.size() - 2] > nums[nums.size() - 3] &&
      nums[nums.size() - 3] > nums[nums.size() - 4] &&
      nums[nums.size() - 4] > nums[nums.size() - 5]) {
    return 2;
  }
  if (nums[nums.size() - 1] < nums[nums.size() - 2] &&
      nums[nums.size() - 2] < nums[nums.size() - 3] &&
      nums[nums.size() - 3] < nums[nums.size() - 4] &&
      nums[nums.size() - 4] < nums[nums.size() - 5]) {
    return 1;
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
    std::deque<char> dirs;
    std::deque<int> curr_nums;
    int left_index = 0;
    int right_index = nums.size() - 1;
    while (curr_nums.size() < nums.size() || check_broken(curr_nums)) {
      int x = check_broken(curr_nums);
      if (x != 0) {
        bool pop_two =
            x == 2 ? nums[right_index] > curr_nums[curr_nums.size() - 2]
                   : nums[right_index] < curr_nums[curr_nums.size() - 2];
        if (pop_two) {
          left_index -= 2;
          curr_nums.pop_back();
          curr_nums.pop_back();
          dirs.pop_back();
          dirs.pop_back();
          curr_nums.push_back(nums[right_index]);
          right_index -= 1;
          dirs.push_back('R');
        } else {
          left_index -= 1;
          curr_nums.pop_back();
          dirs.pop_back();
          curr_nums.push_back(nums[right_index]);
          right_index -= 1;
          dirs.push_back('R');
        }
      } else {
        dirs.push_back('L');
        curr_nums.push_back(nums[left_index]);
        left_index += 1;
      }
    }
    for (auto el : dirs) {
      printf("%c", el);
    }
    printf("\n");
  }
}
