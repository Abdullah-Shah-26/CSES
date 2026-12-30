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

const ll MOD1 = 1e9 + 7;
const ll MOD2 = 1e9 + 9;

const ll BASE1 = 31;
const ll BASE2 = 37;

struct Fenwick {
  int n;
  ll mod;
  vll bit;

  Fenwick(int n, ll mod) : n(n), mod(mod), bit(n + 1, 0) {}

  void add(int i, ll val) {
    val = (val + mod) % mod;

    while (i <= n) {
      bit[i] = (bit[i] + val) % mod;
      i += i & -i;
    }
  }

  ll sum(int i) {
    ll ans = 0;

    while (i > 0) {
      ans = (ans + bit[i]) % mod;
      i -= i & -i;
    }

    return ans;
  }

  ll query(int l, int r) { return (sum(r) - sum(l - 1) + mod) % mod; }
};

struct RollingHash {
  string s;
  int n;
  ll mod;
  vll pw; // powers of base
  Fenwick ft;

  RollingHash(string &str, ll base, ll mod)
      : s(str), mod(mod), pw(str.size() + 1, 1), ft(str.size(), mod) {

    n = s.size();

    for (int i = 1; i <= n; i++) {
      pw[i] = pw[i - 1] * base % mod;
      ft.add(i, (s[i - 1] - 'a' + 1) * pw[i] % mod);
    }
  }

  void update(int i, char ch) {
    ft.add(i, (ch - s[i - 1]) * pw[i] % mod);
    s[i - 1] = ch;
  }

  ll query(int l, int r) { return ft.query(l, r); }
};

bool isPal(RollingHash &fwd, RollingHash &rev, int a, int b) {
  int n = fwd.s.size();

  // Indices in reversed string
  int l = n + 1 - b;
  int r = n + 1 - a;

  // Multiplying to equalize the powers
  return fwd.query(a, b) * fwd.pw[l] % fwd.mod ==
         rev.query(l, r) * rev.pw[a] % rev.mod;
}

void solve() {
  int n, m;
  cin >> n >> m;

  string s;
  cin >> s;

  string t(rall(s));

  RollingHash fwd1(s, BASE1, MOD1);
  RollingHash rev1(t, BASE1, MOD1);
  RollingHash fwd2(s, BASE2, MOD2);
  RollingHash rev2(t, BASE2, MOD2);

  while (m--) {
    int t;
    cin >> t;

    // point update
    if (t == 1) {
      int i;
      cin >> i;

      char ch;
      cin >> ch;

      fwd1.update(i, ch);
      fwd2.update(i, ch);
      rev1.update(n - i + 1, ch);
      rev2.update(n - i + 1, ch);
    } else {
      int l, r;
      cin >> l >> r;

      if (isPal(fwd1, rev1, l, r) && isPal(fwd2, rev2, l, r))
        YES;
      else
        NO;
    }
  }
}

int main() {

  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}