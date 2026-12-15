// prefix: knapTree
// description: 树上背包：在树上选一个包含 root 的连通块，最多 k 个点，求最大总价值，O(nk)。用法：auto f = knapTree(g, root, k, val); f[j] 是恰好选 j 个点的答案（选不出时是很小的负数）
// scope: local
// ==== snippet ====
auto knapTree = [](const vector<vector<int>> &g, int root, int k, const vector<int64> &val) -> vector<int64> {
   const int64 NEG = LLONG_MIN / 4;   // 表示「选不了这么多」
   auto dfs = [&](this auto &&self, int u, int p) -> vector<int64> {
      vector<int64> fu = {NEG, val[u]};   // fu[j]：u 的子树里选 j 个点（一定含 u）的最大价值
      for (int v : g[u]) {
         if (v == p) {
            continue;
         }
         vector<int64> fv = self(v, u);
         // 合并后长度不超过 k + 1，整体 O(nk)
         vector<int64> nu(min(int(fu.size() + fv.size()) - 1, k + 1), NEG);
         copy(fu.begin(), fu.begin() + min(fu.size(), nu.size()), nu.begin());   // v 的子树里一个都不选
         for (int i = 1; i < int(fu.size()); i++) {
            for (int j = 1; j < int(fv.size()) && i + j < int(nu.size()); j++) {
               nu[i + j] = max(nu[i + j], fu[i] + fv[j]);
            }
         }
         fu = nu;
      }
      return fu;
   };
   return dfs(root, -1);
};$0
// ==== test ====
void solve() {
   SNIPPET
   // 0 - 1, 0 - 2, 1 - 3, 1 - 4
   vector<vector<int>> g = {{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
   vector<int64> val = {1, -2, 3, 10, 4};
   auto f = knapTree(g, 0, 5, val);
   assert(f[1] == 1 && f[2] == 4 && f[3] == 9 && f[4] == 13 && f[5] == 16);
   auto h = knapTree(g, 0, 2, val);
   assert(int(h.size()) == 3 && h[2] == 4);

   return;
}
