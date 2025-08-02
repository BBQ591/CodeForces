#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
ll dp[511][511], a[511][511];

void solve() {
  int n, m, k;
  cin >> n >> m >> k;
  for (int i = 1; i <= n; i++) {
    for (int j = 0; j < m; j++)
      cin >> a[i][j];
  }
  for (int i = 0; i <= n; i++) {
    for (int j = 0; j < m; j++)
      dp[i][j] = 1e18;
  }

  dp[0][0] = 0;
  for (int i = 1; i <= n; i++) {
    for (int shift = 0; shift < m; shift++) {
      vector<ll> tmp(m, 1e18);
      for (int j = 0; j < m; j++)
        tmp[j] = dp[i - 1][j] + a[i][(j + shift) % m] + k * 1LL * shift;

      for (int j = 0; j < m; j++)
        tmp[j] = min(tmp[j], tmp[(j + m - 1) % m] + a[i][(j + shift) % m]);
      for (int j = 0; j < m; j++)
        tmp[j] = min(tmp[j], tmp[(j + m - 1) % m] + a[i][(j + shift) % m]);
      for (int j = 0; j < m; j++)
        dp[i][j] = min(dp[i][j], tmp[j]);
    }
    // for(int j=0;j<m;j++)cout<<dp[i][j]<<" ";
    // cout<<'\n';
  }
  cout << dp[n][m - 1] << endl;
}

int main() {
  int t;
  cin >> t;
  for (int i = 0; i < t; i++)
    solve();
}
