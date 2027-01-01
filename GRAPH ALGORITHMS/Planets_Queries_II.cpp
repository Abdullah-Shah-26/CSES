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

1 -> 2 -> 3 -> 4
          ^    |
          |    v
          6 <- 5

7 -> 8 -> 3

Cycle: 3 -> 4 -> 5 -> 6 -> 3

depth[u] = no of jumps until we reach the cycle
entry[u] = which cycle node do we enter
cycleId[u] = which cycle do we reach
cyclePos[u] =  position of u inside its cycle

Ex :
u = 1
depth[1] = 2, entry[1] = 3

u = 2
depth[2] = 1, entry[2] = 3

u = 5
depth[5] = 0, entry[5] = 5, cyclePos[5] = 2


QUERY (u, v): minimum jumps from u to v

1. Different cycleId:
   Cannot reach v -> -1

2. v is in a tree:
   Check if v lies on u's path to the cycle using binary lifting.
   If yes -> depth[u] - depth[v]
   Otherwise -> -1

3. v is in a cycle:
   depth[u] + forward cycle distance from entry[u] to v

   cycle distance =
   (cyclePos[v] - cyclePos[entry[u]] + cycleLen[c]) % cycleLen[c]

==========================
*/

const int LOG = 20;

int n, q;
vi nxt, depth, entry, cycleId, cyclePos, cycleLen;
vi isCycle;
vvi rev, up;

void buildCycles() {
  vi indeg(n + 1);

  for (int u = 1; u <= n; u++) {
    indeg[nxt[u]]++;
  }

  queue<int> qu;

  for (int u = 1; u <= n; u++) {
    if (indeg[u] == 0)
      qu.push(u);
  }

  while (!qu.empty()) {
    int u = qu.front();
    qu.pop();

    int v = nxt[u];

    indeg[v]--;

    if (indeg[v] == 0)
      qu.push(v);
  }

  for (int u = 1; u <= n; u++) {
    isCycle[u] = (indeg[u] > 0);
  }

  for (int u = 1; u <= n; u++) {
    if (!isCycle[u] || cycleId[u] != -1)
      continue;

    int id = cycleLen.size();
    int v = u, pos = 0;

    do {
      cycleId[v] = id;
      cyclePos[v] = pos++;
      entry[v] = v;

      v = nxt[v];
    } while (v != u);

    cycleLen.push_back(pos);
  }
}

void buildTrees() {
  queue<int> qu;

  for (int u = 1; u <= n; u++) {
    if (isCycle[u])
      qu.push(u);
  }

  while (!qu.empty()) {
    int u = qu.front();
    qu.pop();

    for (int v : rev[u]) {
      if (isCycle[v])
        continue;

      depth[v] = depth[u] + 1;
      entry[v] = entry[u];
      cycleId[v] = cycleId[u];

      qu.push(v);
    }
  }
}

void buildLifting() {
  up.assign(LOG, vi(n + 1));

  for (int u = 1; u <= n; u++) {
    up[0][u] = nxt[u];
  }

  for (int k = 1; k < LOG; k++) {
    for (int u = 1; u <= n; u++) {
      up[k][u] = up[k - 1][up[k - 1][u]];
    }
  }
}

int jump(int u, int k) {
  for (int i = 0; i < LOG; i++) {
    if (k & (1 << i)) {
      u = up[i][u];
    }
  }

  return u;
}

int query(int u, int v) {
  if (cycleId[u] != cycleId[v])
    return -1;

  // v is in a tree.
  if (depth[v] > 0) {

    // Does v lie in path b/w u towards cycle
    if (depth[u] < depth[v])
      return -1;

    int d = depth[u] - depth[v];

    return (jump(u, d) == v ? d : -1);
  }

  // v is on a cycle.
  int c = cycleId[u];

  int around = (cyclePos[v] - cyclePos[entry[u]] + cycleLen[c]) % cycleLen[c];

  return depth[u] + around;
}

void solve() {

  cin >> n >> q;

  nxt.resize(n + 1);
  depth.assign(n + 1, 0);
  entry.assign(n + 1, 0);
  cycleId.assign(n + 1, -1);
  cyclePos.assign(n + 1, 0);
  isCycle.assign(n + 1, 0);
  rev.resize(n + 1);

  for (int u = 1; u <= n; u++) {
    cin >> nxt[u];
    rev[nxt[u]].push_back(u);
  }

  buildCycles();
  buildTrees();
  buildLifting();

  while (q--) {
    int u, v;
    cin >> u >> v;

    cout << query(u, v) << '\n';
  }
}

int main() {

  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}