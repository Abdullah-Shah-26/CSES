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

Manacher algorithm

==========================
*/

string manacher(string &s) {
  int n = s.size();

  vi odd(n), even(n);

  // Odd len pali
  int l = 0, r = -1;

  for (int i = 0; i < n; i++) {

    // Considering i as center and k = radius
    int k = (i > r) ? 1 : min(odd[l + r - i], r - i + 1);

    while (i - k >= 0 && i + k < n && s[i - k] == s[i + k])
      k++;

    odd[i] = k;

    if (i + k - 1 > r) {
      l = i - k + 1;
      r = i + k - 1;
    }
  }

  // Even len pali
  l = 0, r = -1;

  for (int i = 0; i < n; i++) {
    int k = (i > r) ? 0 : min(even[l + r - i + 1], r - i + 1);

    while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k])
      k++;

    even[i] = k;

    if (i + k - 1 > r) {
      l = i - k;
      r = i + k - 1;
    }
  }

  int st = 0, maxL = 0;

  for (int i = 0; i < n; i++) {
    int L = 2 * odd[i] - 1;

    if (L > maxL) {
      maxL = L;
      st = i - odd[i] + 1;
    }

    L = 2 * even[i];

    if (L > maxL) {
      maxL = L;
      st = i - even[i];
    }
  }

  return s.substr(st, maxL);
}

void solve() {
  string s;
  cin >> s;

  cout << manacher(s) << endl;
}

int main() {

  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}