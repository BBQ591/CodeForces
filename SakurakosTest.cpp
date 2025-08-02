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

int bin_search(int lo, int hi, int mod, std::vector<int> &arr, int target) {
  int mid = (lo + hi) / 2;
  if (arr[mid] % mod < target) {
    if (hi - lo <= 1) {
      return hi;
    }
    return bin_search(mid, hi, mod, arr, target);
  }
  if (hi - lo <= 1) {
    return lo;
  }
  return bin_search(lo, mid, mod, arr, target);
}

int main() {
  int t;
  std::cin >> t;
  while (t--) {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> arr;

    for (int i = 0; i < n; i++) {
      int x;
      std::cin >> x;
      arr.push_back(x);
    }

    std::vector<int> xs;
    int max_val = 0;
    for (int i = 0; i < q; i++) {
      int x;
      std::cin >> x;
      max_val = std::max(max_val, x);
    }
    std::vector<int> dp = std::vector<int>(max_val + 2);
    int currMedian = arr[(arr.size() - 1) / 2];
    for (int i = max_val; i > 0; i--) {
      int index = bin_search(0, arr.size() - 1, INT32_MAX, arr, i);
      int bin1 = INT32_MAX;
      int bin2 = INT32_MAX;
      printf("INDEX: %d\n", index);
      while (currMedian >= 0 && bin1 + bin2 - index > (arr.size() - 1) / 2) {
        int bin1 = bin_search(0, index - 1, i, arr, currMedian);
        int bin2 = bin_search(index, arr.size() - 1, i, arr, currMedian);
        printf("BIN1: %d, BIN2: %d\n", bin1, bin2);
        currMedian -= 1;
      }
      dp[i] = currMedian;
    }
    for (auto el : dp) {
      printf("%d\n", el);
    }
  }
}
