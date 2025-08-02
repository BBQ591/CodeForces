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

bool works(std::vector<int> &health, std::vector<int> &positions, int moves,
           int damage, int k) {
  std::deque<int> starts;
  std::deque<int> ends;
  for (int i = 0; i < health.size(); i++) {
    int min_damage = (health[i] + moves - 1) / moves;
    if (min_damage > damage) {
      continue;
    }
    int diff = damage - min_damage;
    starts.push_back(positions[i] - diff);
    ends.push_back(positions[i] + diff);
  }
  std::sort(starts.begin(), starts.end());
  std::sort(ends.begin(), ends.end());
  int together = 0;
  while (starts.size() > 0) {
    if (starts[0] <= ends[0]) {
      together += 1;
      starts.pop_front();
    } else {
      together -= 1;
      ends.pop_front();
    }
    if (together >= k) {
      return true;
    }
  }
  return false;
}

int binary_search(int64_t lo, int64_t hi, std::vector<int> &health,
                  std::vector<int> &positions, int damage, int k) {
  int mid = (lo + hi) / 2;
  if (works(health, positions, mid, damage, k)) {
    if (hi - lo <= 1) {
      return lo;
    }
    return binary_search(lo, mid, health, positions, damage, k);
  }
  if (hi - lo <= 0) {
    return -1;
  }
  return binary_search(mid + 1, hi, health, positions, damage, k);
}

int main() {
  int t;
  std::cin >> t;
  while (t--) {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<int> health;
    std::vector<int> positions;
    for (int i = 0; i < n; i++) {
      int x;
      std::cin >> x;
      health.push_back(x);
    }
    for (int i = 0; i < n; i++) {
      int x;
      std::cin >> x;
      positions.push_back(x);
    }
    printf("%d\n", binary_search(1, INT32_MAX - 1, health, positions, m, k));
  }
}
