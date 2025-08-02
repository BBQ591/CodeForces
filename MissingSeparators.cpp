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

void find_dp(std::vector<std::vector<int>> &dp, std::vector<char> word,
             int prev_index, int curr_index,
             std::vector<std::vector<int>> dist_dp) {
  if (curr_index >= word.size()) {
    dp[prev_index][curr_index] = 0;
    return;
  }
  if (dp[prev_index][curr_index] != INT32_MIN) {
    printf("HEREE\n");
    return;
  }
  int curr_ans = INT32_MIN + 1;
  int index = dist_dp[prev_index][curr_index] + 1;
  if ((int)word[index + curr_index] > (int)word[index + prev_index]) {
    find_dp(dp, word, curr_index,
            dist_dp[prev_index][curr_index] + 1 + curr_index, dist_dp);
  }
  curr_ans = std::max(
      curr_ans,
      dp[curr_index][dist_dp[prev_index][curr_index] + 1 + curr_index] + 1);
  dp[prev_index][curr_index] = curr_ans;
}

void find_first_greater(std::vector<std::vector<int>> &dp,
                        std::vector<char> word, int prev_index,
                        int curr_index) {
  if (prev_index >= word.size() || curr_index >= word.size()) {
    dp[prev_index][curr_index] = 0;
    return;
  }
  find_first_greater(dp, word, prev_index + 1, curr_index + 1);
  if (word[curr_index] == word[prev_index]) {
    dp[prev_index][curr_index] = dp[prev_index + 1][curr_index + 1] + 1;
  } else {
    dp[prev_index][curr_index] = 0;
  }
}

int main() {
  std::string s;
  std::getline(std::cin, s); // or std::cin >> s;

  std::vector<char> word(s.begin(), s.end());

  std::vector<std::vector<int>> dp;
  std::vector<std::vector<int>> dp_dist;

  for (int i = 0; i < word.size() + 1; i++) {
    dp_dist.push_back(std::vector<int>());

    dp.push_back(std::vector<int>());
    for (int j = 0; j < word.size() + 1; j++) {
      dp[i].push_back(INT32_MIN);

      dp_dist[i].push_back(INT32_MIN);
    }
  }
  for (int i = 0; i < word.size(); i++) {
    for (int j = 0; j < word.size(); j++) {
      if (dp_dist[i][j] != INT32_MIN) {
        continue;
      }
      find_first_greater(dp_dist, word, i, j);
    }
  }
  printf("HEREEE|n\n\n\n");
  fflush(stdout);
  for (int i = 0; i < word.size(); i++) {
    find_dp(dp, word, 0, i + 1, dp_dist);
  }
  std::vector<std::vector<char>> ans;
  int prev_index = 0;
  while (prev_index < word.size()) {
    int max = INT32_MIN;
    int index = -1;
    for (int i = 0; i < dp[0].size(); i++) {
      if (dp[prev_index][i] > max) {
        max = dp[prev_index][i];
        index = i;
      }
    }
    ans.push_back(std::vector<char>());
    for (int i = prev_index; i < index; i++) {
      ans[ans.size() - 1].push_back(word[i]);
    }
    prev_index = index;
  }
  int max = INT32_MIN;
  for (auto el : dp[0]) {
    max = std::max(max, el + 1);
  }
  printf("%d\n", max);
  for (auto word : ans) {
    for (auto character : word) {
      printf("%c", character);
    }
    printf("\n");
  }

  for (auto row : dp_dist) {
    for (auto el : row) {
      printf("%d ", el);
    }
    printf("\n");
  }
}
