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

Bitset

==========================
*/

const int N = 50000;

void solve() {
  int n, m;
  cin >> n >> m;

  vector<bitset<N>> reach(n);
  vvi adj(n), radj(n);
  vi indeg(n, 0);

  for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    u--;
    v--;
    adj[u].pb(v);
    radj[v].pb(u);
    indeg[u]++;
  }

  // Reverse topo sort
  // Since we want info of v before u
  // bitset reach[u] depends on reach[v]
  vi revTopo;
  queue<int> q;

  for (int i = 0; i < n; i++)
    if (indeg[i] == 0)
      q.push(i);

  while (!q.empty()) {
    auto u = q.front();
    q.pop();

    revTopo.pb(u);

    for (int v : radj[u]) {
      indeg[v]--;

      if (indeg[v] == 0)
        q.push(v);
    }
  }

  for (int u = 0; u < n; u++)
    reach[u][u] = 1;

  for (int u : revTopo) {
    for (int v : adj[u]) {
      reach[u] |= reach[v];
    }
  }

  for (int u = 0; u < n; u++) {
    cout << reach[u].count() << " ";
  }
}

int main() {

  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}