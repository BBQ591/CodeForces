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

void dfs(std::unordered_map<int, std::vector<int>> &edges,
         std::unordered_map<int, int> &dp, std::unordered_map<int, int> &ans,
         int curr_node, std::unordered_set<int> &visited) {
  if (dp.count(curr_node) > 0) {
    return;
  }
  bool is_leaf = true;
  for (auto el : edges[curr_node]) {
    if (visited.count(el) == 0) {
      is_leaf = false;
      break;
    }
  }
  if (is_leaf) {
    dp[curr_node] = 0;
    ans[curr_node] = 0;
    return;
  }
  int temp_ans = INT32_MIN;
  std::vector<int> temp_dp;
  temp_dp.push_back(0);
  temp_dp.push_back(0);
  visited.insert(curr_node);
  // printf("NODE: %d\n", curr_node);

  for (int i = 0; i < edges[curr_node].size(); i++) {
    if (visited.count(edges[curr_node][i]) > 0) {
      continue;
    }
    dfs(edges, dp, ans, edges[curr_node][i], visited);
    temp_dp.push_back(dp[edges[curr_node][i]]);
  }
  std::sort(temp_dp.begin(), temp_dp.end());
  int num_children = edges[curr_node].size() - (curr_node != 1);
  // printf("NODE: %d, NUM_CHILDREN: %d\n", curr_node, num_children);
  ans[curr_node] = std::max(num_children + (curr_node != 1),
                            std::max(num_children + (curr_node != 1) +
                                         temp_dp[temp_dp.size() - 1] - 1,
                                     num_children + (curr_node != 1) +
                                         temp_dp[temp_dp.size() - 1] +
                                         temp_dp[temp_dp.size() - 2] - 2));
  dp[curr_node] =
      std::max(num_children, num_children + temp_dp[temp_dp.size() - 1] - 1);
}

int main() {
  int t;
  std::cin >> t;
  int tc = 0;
  while (t--) {
    tc += 1;
    int n;
    std::cin >> n;
    std::unordered_map<int, std::vector<int>> edges;
    for (int i = 0; i < n - 1; i++) {
      int x, y;
      std::cin >> x >> y;
      edges[x].push_back(y);
      edges[y].push_back(x);
    }
    std::unordered_map<int, int> dp;
    std::unordered_map<int, int> ans;
    std::unordered_set<int> visited;
    dfs(edges, dp, ans, 1, visited);
    for (auto el : ans) {
      // printf("NODE: %d, DP: %d\n", el.first, el.second);
    }
    int new_ans = INT32_MIN;
    for (auto el : ans) {
      new_ans = std::max(new_ans, el.second);
    }
    printf("%d\n", new_ans);
  }
}
