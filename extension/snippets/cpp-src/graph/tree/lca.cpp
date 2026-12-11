// prefix: lca
// description: 最近公共祖先（倍增）：树上两个点往上走，碰到的第一个共同祖先。用法：LCA t(g, root); t.lca(u, v); t.dist(u, v) 是两点之间的边数
// scope: global
// ==== snippet ====
// 倍增 LCA：预处理 O(n log n)，每次查询 O(log n)
struct LCA {
   int lg = 1;
   vector<int> dep;
   vector<vector<int>> pa;   // pa[k][v]：v 往上跳 2^k 步到的点，跳过根就停在根

   LCA(const vector<vector<int>> &g, int root) {
      int n = int(g.size());
      while ((1 << lg) < n) {
         lg++;
      }
      dep.assign(n, 0);
      pa.assign(lg + 1, vector<int>(n, root));
      auto dfs = [&](this auto &&self, int u, int p) -> void {
         pa[0][u] = p;
         for (int v : g[u]) {
            if (v != p) {
               dep[v] = dep[u] + 1;
               self(v, u);
            }
         }
      };
      dfs(root, root);
      for (int k = 1; k <= lg; k++) {
         for (int v = 0; v < n; v++) {
            pa[k][v] = pa[k - 1][pa[k - 1][v]];
         }
      }
   }
   int lca(int u, int v) {
      if (dep[u] > dep[v]) {
         swap(u, v);
      }
      for (int k = lg; k >= 0; k--) {   // 先把 v 提到和 u 一样深
         if (dep[v] - (1 << k) >= dep[u]) {
            v = pa[k][v];
         }
      }
      if (u == v) {
         return u;
      }
      for (int k = lg; k >= 0; k--) {
         if (pa[k][u] != pa[k][v]) {
            u = pa[k][u];
            v = pa[k][v];
         }
      }
      return pa[0][u];
   }
   int dist(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
};
$0
// ==== test ====
void solve() {
   int n = 9;
   vector<int> par = {-1, 0, 0, 1, 1, 2, 4, 4, 6};
   vector<vector<int>> g(n);
   for (int v = 1; v < n; v++) {
      g[v].push_back(par[v]);
      g[par[v]].push_back(v);
   }
   LCA t(g, 0);
   // 暴力：u 的祖先集合里，v 往上第一个命中的
   for (int u = 0; u < n; u++) {
      for (int v = 0; v < n; v++) {
         set<int> anc;
         for (int x = u; x != -1; x = par[x]) {
            anc.insert(x);
         }
         int w = v;
         while (!anc.count(w)) {
            w = par[w];
         }
         assert(t.lca(u, v) == w);
      }
   }
   assert(t.dist(8, 3) == 4 && t.dist(5, 7) == 5);

   return;
}
