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

const int N = 100005;

int n, m;
vi adj[N];
vpii bridges;

bool vis[N];
int tin[N], low[N];

int timer;

void dfs(int u, int p) {
  vis[u] = true;
  tin[u] = low[u] = timer++;

  for (int v : adj[u]) {
    if (v == p)
      continue;

    if (!vis[v]) {
      dfs(v, u);

      low[u] = min(low[u], low[v]);

      if (low[v] > tin[u]) {
        bridges.pb({u, v});
      }
    } else {
      low[u] = min(low[u], tin[v]);
    }
  }
}

void solve() {
  cin >> n >> m;

  for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    u--;
    v--;
    adj[u].pb(v);
    adj[v].pb(u);
  }

  timer = 0;

  // Graph may be disconnected
  for (int u = 0; u < n; u++) {
    if (!vis[u]) {
      dfs(u, -1);
    }
  }

  cout << (int)bridges.size() << endl;

  for (auto &[u, v] : bridges) {
    int a = min(u, v);
    int b = max(u, v);
    cout << ++a << " " << ++b << endl;
  }
}

int main() {

  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}