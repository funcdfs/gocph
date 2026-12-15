// prefix: treeDP
// description: 树形 DP（树上最大权独立集）：选一些点，相邻的两个点不能同时选，让选中的点权值之和最大。用法：int64 best = treeDP(g, w); g 是邻接表，根是 0；换题目时改 dfs 里的转移
// scope: local
// ==== snippet ====
auto treeDP = [](const vector<vector<int>> &g, const vector<int64> &w) -> int64 {
   int n = int(g.size());
   vector<array<int64, 2>> f(n, {0, 0});   // f[u][0]：不选 u 时子树的最大值；f[u][1]：选 u
   auto dfs = [&](this auto &&self, int u, int p) -> void {
      f[u][1] = w[u];
      for (int v : g[u]) {
         if (v != p) {
            self(v, u);
            f[u][0] += max(f[v][0], f[v][1]);
            f[u][1] += f[v][0];
         }
      }
   };
   dfs(0, -1);
   return max(f[0][0], f[0][1]);
};$0
// ==== test ====
void solve() {
   SNIPPET
   // 0 - 1, 0 - 2, 1 - 3, 1 - 4, 2 - 5
   vector<vector<int>> g = {{1, 2}, {0, 3, 4}, {0, 5}, {1}, {1}, {2}};
   vector<int64> w = {5, 8, 2, 3, 4, -1};
   int n = int(g.size());
   int64 want = 0;
   for (int mask = 0; mask < (1 << n); mask++) {
      bool okSet = true;
      int64 sum = 0;
      for (int u = 0; u < n; u++) {
         if (mask >> u & 1) {
            sum += w[u];
            for (int v : g[u]) {
               okSet = okSet && !(mask >> v & 1);
            }
         }
      }
      if (okSet) {
         want = max(want, sum);
      }
   }
   assert(treeDP(g, w) == want);

   return;
}
