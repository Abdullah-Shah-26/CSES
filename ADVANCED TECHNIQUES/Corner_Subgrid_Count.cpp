#include <bits/stdc++.h>

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("popcnt")

using namespace std;

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using vll = vector<ll>;
using vvll = vector<vector<ll>>;
using vs = vector<string>;
using vb = vector<bool>;
using vvb = vector<vector<bool>>;
using vpii = vector<pii>;
using vvpii = vector<vector<pii>>;
using vpll = vector<pll>;
using vvpll = vector<vector<pll>>;
using T = tuple<ll, ll, ll>;

const int INF = 1e9;
const ll LINF = 4e18;
const int MOD = 1e9 + 7;

static const auto fastio = []() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  return 0;
}();

#define rv(a)         \
  for (auto &x : (a)) \
  cin >> x
#define all(x) begin(x), end(x)
#define rall(x) rbegin(x), rend(x)
#define pb push_back
#define YES cout << "YES\n"
#define NO cout << "NO\n"
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define endl '\n'

/*
==========================

1 = black
0 = white

==========================
*/

void solve() {
  int n;
  cin >> n;

  vector<bitset<3000>> grid(n);

  for (int i = 0; i < n; i++) {
    string s;
    cin >> s;

    grid[i] = bitset<3000>(s);
  }

  ll ans = 0;

  // i = first row
  // j = second row

  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {

      // No of columns that are have 1 in both rows
      int cnt = (grid[i] & grid[j]).count();

      ans += 1LL * (cnt * (cnt - 1)) / 2;
    }
  }

  cout << ans << endl;
}

int main() {

  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}