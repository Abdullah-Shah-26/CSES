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

! Lengauer–Tarjan for computing dominators in a directed graph.

1 DFS numbering — assigns an order to vertices.

2 Semi-dominators (sdom) — helps determine dominator relationships.

3 DSU (Non conventional) — to efficiently processes ancestor relationships.

4 Immediate dominators (idom) — constructs the dominator tree.

num[u]	  DFS number of original vertex u
rev[i]	  Original vertex having DFS number i
par[i]	  DFS-tree parent
sdom[i]	  Semi-dominator
dom[i]	  Temporary dominator
idom[u]	  Immediate dominator of original vertex u
p[v]	    DSU parent
label[v]	Best label maintained by DSU
bucket[i]	Vertices waiting to be processed for semi-dominator i

==========================
*/

class DSU {
  vi p, label;
  const vi &sdom;

  void compress(int v) {
    if (p[p[v]] != p[v]) {
      int pv = p[v];
      compress(pv);

      if (sdom[label[pv]] < sdom[label[v]]) {
        label[v] = label[pv];
      }

      p[v] = p[pv];
    }
  }

public:
  DSU(int n, const vi &s) : p(n + 1), label(n + 1), sdom(s) {
    iota(p.begin(), p.end(), 0);
    iota(label.begin(), label.end(), 0);
  }

  int eval(int v) {
    if (p[v] == v)
      return v;

    compress(v);
    return label[v];
  }

  void link(int u, int v) { p[v] = u; }
};

class DominatorTree {
  int n, timer = 0;

  vector<vi> g, rg, bucket;
  vi num, rev, par, sdom, dom, idom;

  DSU dsu;

  void dfs(int u) {
    num[u] = ++timer;
    rev[timer] = u;
    sdom[timer] = timer;

    for (int v : g[u]) {
      if (!num[v]) {
        dfs(v);
        par[num[v]] = num[u];
      }
    }
  }

public:
  DominatorTree(int n)
      : n(n), g(n + 1), rg(n + 1), bucket(n + 1), num(n + 1), rev(n + 1),
        par(n + 1), sdom(n + 1), dom(n + 1), idom(n + 1), dsu(n, sdom) {}

  void addEdge(int u, int v) {
    g[u].push_back(v);
    rg[v].push_back(u);
  }

  vi getCriticalCities() {
    function<void(int)> dfsFn = [&](int u) { dfs(u); };

    dfsFn(1);

    for (int i = timer; i >= 1; i--) {
      for (int v : rg[rev[i]]) {
        if (!num[v])
          continue;

        sdom[i] = min(sdom[i], sdom[dsu.eval(num[v])]);
      }

      if (i > 1) {
        bucket[sdom[i]].push_back(i);
      }

      for (int w : bucket[i]) {
        int v = dsu.eval(w);

        dom[w] = (sdom[v] == sdom[w] ? sdom[w] : v);
      }

      if (i > 1) {
        dsu.link(par[i], i);
      }
    }

    for (int i = 2; i <= timer; i++) {
      if (dom[i] != sdom[i]) {
        dom[i] = dom[dom[i]];
      }

      idom[rev[i]] = rev[dom[i]];
    }

    vi ans;

    int v = n;

    while (v != 1) {
      ans.push_back(v);
      v = idom[v];
    }

    ans.push_back(1);
    reverse(ans.begin(), ans.end());

    return ans;
  }
};

void solve() {

  int n, m;
  cin >> n >> m;

  DominatorTree dt(n);

  while (m--) {
    int u, v;
    cin >> u >> v;
    dt.addEdge(u, v);
  }

  vi ans = dt.getCriticalCities();

  sort(begin(ans), end(ans));

  cout << ans.size() << '\n';

  for (int v : ans) {
    cout << v << ' ';
  }

  cout << '\n';
}

int main() {

  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}