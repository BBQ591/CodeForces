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
    int n, m;
    std::cin >> n >> m;
    if (m > 2 * n - 1) {
      printf("NO\n");
      continue;
    }
    printf("YES\n");
    std::vector<std::vector<int>> ans(2 * n, std::vector<int>(m));
    for (int column = 0; column < m; column++) {
      for (int row = 0; row < 2 * n; row++) {
        ans[(row + column) % (2 * n)][column] = row / 2 + 1;
      }
    }
    for (int row = 0; row < 2 * n; row++) {
      for (int column = 0; column < m; column++) {
        printf("%d ", ans[row][column]);
      }
      printf("\n");
    }
  }
}
