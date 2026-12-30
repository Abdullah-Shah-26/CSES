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

DP + Trie

dp[i] = no of ways to construct first i chars of string s

==========================
*/

class TrieNode {
public:
  TrieNode *child[26];
  bool isEnd;

  TrieNode() {
    for (int i = 0; i < 26; i++)
      child[i] = NULL;

    isEnd = false;
  }
};

class Trie {
private:
  TrieNode *root;

public:
  Trie() { root = new TrieNode(); }

  void insert(string &s) {
    TrieNode *cur = root;

    for (char ch : s) {
      int i = ch - 'a';

      if (cur->child[i] == NULL)
        cur->child[i] = new TrieNode();

      cur = cur->child[i];
    }

    cur->isEnd = true;
  }

  TrieNode *getRoot() { return root; }
};

void solve() {
  string s;
  cin >> s;

  int n = s.size();

  int k;
  cin >> k;

  Trie trie;

  // Inserting all dict words into trie
  for (int i = 0; i < k; i++) {
    string w;
    cin >> w;
    trie.insert(w);
  }

  vll dp(n + 1, 0);
  dp[0] = 1;

  for (int i = 0; i < n; i++) {
    if (dp[i] == 0)
      continue;

    TrieNode *cur = trie.getRoot();

    for (int j = i; j < n; j++) {
      int idx = s[j] - 'a';

      // The cur substr doesn't match with (dict word) 
      if (cur->child[idx] == NULL)
        break;

      cur = cur->child[idx];

      // used the dict word to match string from [i..j]
      if (cur->isEnd) {
        dp[j + 1] = (dp[j + 1] + dp[i]) % MOD;
      }
    }
  }

  cout << dp[n] << endl;
}

int main() {

  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}