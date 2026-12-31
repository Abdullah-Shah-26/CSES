#include <bits/stdc++.h>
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



==========================
*/

void solve() {
  int n;
  ll x;
  cin >> n >> x;

  vll a(n);
  for (auto &v : a)
    cin >> v;

  int mid = n / 2;

  vll left, right;

  for (int mask = 0; mask < (1 << mid); mask++) {
    ll sum = 0;

    for (int i = 0; i < mid; i++) {
      if (mask & (1 << i)) {
        sum += a[i];
      }
    }

    left.pb(sum);
  }

  for (int mask = 0; mask < (1 << (n - mid)); mask++) {
    ll sum = 0;

    for (int i = 0; i < n - mid; i++) {
      if (mask & (1 << i))
        sum += a[i + mid];
    }

    right.pb(sum);
  }

  sort(all(right));

  ll ans = 0;

  for (auto sum : left) {
    ll need = x - sum;

    auto l = lower_bound(all(right), need);
    auto r = upper_bound(all(right), need);

    ans += r - l;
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