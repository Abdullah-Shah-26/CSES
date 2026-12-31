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

Kruskal reconsturction tree

DSU + (LCA + Binary Lifting)

==========================
*/

const int LOG = 25;

class DSU {
public:
  vi par, sz;

  // compNode[x] = reconstruction tree root which represents the comp whose dsu leader = x
  vi compNode;

  DSU(int n) {
    par.resize(n + 1);
    sz.assign(n + 1, 1);
    compNode.resize(n + 1);

    iota(par.begin(), par.end(), 0);
    iota(compNode.begin(), compNode.end(), 0);
  }

  int find(int x) {
    if (x == par[x])
      return x;

    return par[x] = find(par[x]);
  }

  int unite(int a, int b, int id, vvi &adj) {
    a = find(a);
    b = find(b);

    if (a == b)
      return 0;

    int left = compNode[a];
    int right = compNode[b];

    adj[id].pb(left);
    adj[id].pb(right);

    if (sz[a] < sz[b])
      swap(a, b);

    par[b] = a;
    sz[a] += sz[b];
    compNode[a] = id;

    return 1;
  }
};

void solve() {
  int n, m, q;
  cin >> n >> m >> q;

  int N = 2 * n + 5;

  vvi adj(N);
  vi wt(N);

  DSU dsu(n);

  int id = n;

  for (int i = 1; i <= m; i++) {
    int u, v;
    cin >> u >> v;

    if (dsu.find(u) == dsu.find(v))
      continue;

    // Merged
    id++;
    dsu.unite(u, v, id, adj);

    // Day at which (u, v) merged
    wt[id] = i;
  }

  vi depth(N, 0);
  vvi up(N, vi(LOG));

  function<void(int, int)> dfs = [&](int u, int p) {
    up[u][0] = p;

    for (int v : adj[u]) {
      depth[v] = depth[u] + 1;
      dfs(v, u);
    }
  };

  // Traversing every root of reconsturction tree
  for (int i = 1; i <= n; i++) {
    if (dsu.find(i) != i)
      continue;

    int root = dsu.compNode[i];
    dfs(root, root);
  }

  for (int j = 1; j < LOG; j++) {
    for (int u = 1; u <= id; u++) {
      up[u][j] = up[up[u][j - 1]][j - 1];
    }
  }

  auto LCA = [&](int u, int v) {
    if (depth[u] < depth[v])
      swap(u, v);

    int diff = depth[u] - depth[v];

    for (int j = 0; j < LOG; j++) {
      if (diff & (1 << j)) {
        u = up[u][j];
      }
    }

    if (u == v)
      return u;

    for (int j = LOG - 1; j >= 0; j--) {
      if (up[u][j] != up[v][j]) {
        u = up[u][j];
        v = up[v][j];
      }
    }

    return up[u][0];
  };

  while (q--) {
    int u, v;
    cin >> u >> v;

    if (dsu.find(u) != dsu.find(v)) {
      cout << -1 << endl;
    } else {
      cout << wt[LCA(u, v)] << endl;
    }
  }

  return;
}

int main() {

  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}