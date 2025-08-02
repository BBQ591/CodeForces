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

int temp() { return 0; }

int main() {
  int n;
  std::cin >> n;
  std::vector<int> finalStandings;
  for (int i = 0; i < n; i++) {
    int x;
    std::cin >> x;
    finalStandings.push_back(x);
  }
  std::vector<int> curr;
  for (int i = 1; i <= n; i++) {
    curr.push_back(i);
  }
  std::vector<std::pair<int, int>> ans;

  for (int i = curr.size() - 1; i >= 0; i--) {
    //     for (int j = 0; j < curr.size(); j++)
    //     {
    //         printf("%d ", curr[j]);
    //     }
    //     printf("\n");
    int currNum = finalStandings[i];
    int newIndex = -1;
    for (int j = 0; j < curr.size(); j++) {
      if (curr[j] == currNum) {
        newIndex = j;
        break;
      }
    }
    for (int j = newIndex - 1; j >= 0; j--) {
      ans.push_back({currNum, curr[j]});
    }
    curr.erase(std::remove(curr.begin(), curr.end(), currNum), curr.end());
    curr.insert(curr.begin(), currNum);
    for (int j = 1; j <= i; j++) {
      ans.push_back({curr[j], currNum});
    }
    curr.erase(std::remove(curr.begin(), curr.end(), currNum), curr.end());
    curr.insert(curr.begin() + i, currNum);
  }
  // for (int j = 0; j < curr.size(); j++)
  // {
  //     printf("%d ", curr[j]);
  // }
  // printf("\n");
  printf("%zu\n", ans.size());
  for (int i = 0; i < ans.size(); i++) {
    printf("%d %d\n", ans[i].first, ans[i].second);
  }
  temp();
}
