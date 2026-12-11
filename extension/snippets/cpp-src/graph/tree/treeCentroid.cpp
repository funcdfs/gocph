// prefix: treeCentroid
// description: 树的重心：以它为根时最大的子树最小，可能有一个也可能有两个。用法：auto cs = treeCentroid(g); cs[0] 就是一个重心
// scope: global
// ==== snippet ====
// 树的重心：删掉它以后每一块都不超过 n / 2
vector<int> treeCentroid(const vector<vector<int>> &g) {
   int n = int(g.size());
   vector<int> siz(n, 1), res;
   auto dfs = [&](this auto &&self, int u, int p) -> void {
      int mx = 0;   // 删掉 u 以后最大的一块
      for (int v : g[u]) {
         if (v != p) {
            self(v, u);
            siz[u] += siz[v];
            mx = max(mx, siz[v]);
         }
      }
      mx = max(mx, n - siz[u]);
      if (mx <= n / 2) {
         res.push_back(u);
      }
   };
   dfs(0, -1);
   return res;
}
$0
// ==== test ====
void solve() {
   auto build = [](const vector<int> &par) {
      int n = int(par.size());
      vector<vector<int>> g(n);
      for (int v = 1; v < n; v++) {
         g[v].push_back(par[v]);
         g[par[v]].push_back(v);
      }
      return g;
   };
   auto chain = build({-1, 0, 1, 2, 3});   // 0-1-2-3-4
   assert((treeCentroid(chain) == vector<int>{2}));
   auto even = build({-1, 0, 1, 2});   // 0-1-2-3
   auto cs = treeCentroid(even);
   sort(cs.begin(), cs.end());
   assert((cs == vector<int>{1, 2}));
   auto star = build({-1, 0, 0, 0, 3, 3, 3});
   assert((treeCentroid(star) == vector<int>{3}) || (treeCentroid(star) == vector<int>{0}));

   return;
}
