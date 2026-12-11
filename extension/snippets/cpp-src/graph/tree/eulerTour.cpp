// prefix: eulerTour
// description: 欧拉序（DFS 序）：tin[v] 是进入 v 的时刻，tout[v] 是离开 v 的时刻，v 的子树正好占 [tin[v], tout[v]) 这一段，子树操作就变成区间操作。用法：auto [tin, tout] = eulerTour(g, root);
// scope: global
// ==== snippet ====
// DFS 序：子树 v 对应区间 [tin[v], tout[v])；u 是 v 的祖先 <=> tin[u] <= tin[v] && tout[v] <= tout[u]
pair<vector<int>, vector<int>> eulerTour(const vector<vector<int>> &g, int root) {
   int n = int(g.size());
   vector<int> tin(n, 0), tout(n, 0);
   int timer = 0;
   auto dfs = [&](this auto &&self, int u, int p) -> void {
      tin[u] = timer++;
      for (int v : g[u]) {
         if (v != p) {
            self(v, u);
         }
      }
      tout[u] = timer;
   };
   dfs(root, -1);
   return {tin, tout};
}
$0
// ==== test ====
void solve() {
   int n = 7;
   vector<int> par = {-1, 0, 0, 1, 1, 2, 5};
   vector<vector<int>> g(n);
   for (int v = 1; v < n; v++) {
      g[v].push_back(par[v]);
      g[par[v]].push_back(v);
   }
   auto [tin, tout] = eulerTour(g, 0);
   assert(tin[0] == 0 && tout[0] == n);
   for (int u = 0; u < n; u++) {
      int siz = 0;
      for (int v = 0; v < n; v++) {
         bool anc = false;   // 暴力：u 是不是 v 的祖先（含自己）
         for (int x = v; x != -1; x = par[x]) {
            anc = anc || x == u;
         }
         siz += anc;
         assert(anc == (tin[u] <= tin[v] && tin[v] < tout[u]));
      }
      assert(tout[u] - tin[u] == siz);
   }

   return;
}
