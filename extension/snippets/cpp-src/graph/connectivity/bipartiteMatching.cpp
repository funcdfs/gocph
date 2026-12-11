// prefix: bipartiteMatching
// description: 二分图最大匹配（匈牙利算法）：左右两边的点两两配对，求最多配几对。用法：auto [cnt, matchL] = bipartiteMatching(g, nRight); g[u] 是左边 u 能连的右边点，matchL[u] 是 u 配到的右边点（没配上是 -1）
// scope: global
// ==== snippet ====
// 二分图最大匹配：g[u] 是左边点 u 相连的右边点，nRight 是右边点数；返回 {匹配数, matchL}
pair<int, vector<int>> bipartiteMatching(const vector<vector<int>> &g, int nRight) {
   int n = int(g.size());
   vector<int> matchL(n, -1), matchR(nRight, -1), vis(nRight, -1);
   auto dfs = [&](this auto &&self, int u, int stamp) -> bool {
      for (int v : g[u]) {
         if (vis[v] == stamp) {
            continue;
         }
         vis[v] = stamp;
         if (matchR[v] == -1 || self(matchR[v], stamp)) {
            matchL[u] = v;
            matchR[v] = u;
            return true;
         }
      }
      return false;
   };
   int cnt = 0;
   for (int u = 0; u < n; u++) {
      if (dfs(u, u)) {
         cnt++;
      }
   }
   return {cnt, matchL};
}
$0
// ==== test ====
void solve() {
   vector<vector<int>> g = {{0, 1}, {0}, {1, 2}, {2}};
   auto [cnt, matchL] = bipartiteMatching(g, 3);
   assert(cnt == 3);
   set<int> used;
   for (int u = 0; u < 4; u++) {
      if (matchL[u] != -1) {
         assert(find(g[u].begin(), g[u].end(), matchL[u]) != g[u].end());
         assert(used.insert(matchL[u]).second);
      }
   }
   vector<vector<int>> h = {{0}, {0}, {0, 1}};
   assert(bipartiteMatching(h, 2).first == 2);

   return;
}
