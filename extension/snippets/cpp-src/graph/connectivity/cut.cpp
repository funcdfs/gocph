// prefix: cut
// description: 无向图的割点和桥：割点是拿掉后图会断开的点，桥是拿掉后图会断开的边。用法：auto [isCut, bridges] = cut(g); g 每条边两端各存一次，允许重边
// scope: global
// ==== snippet ====
// 割点和桥（Tarjan）：返回 {isCut, bridges}，bridges 里每项是 {u, v}
pair<vector<bool>, vector<pair<int, int>>> cut(const vector<vector<int>> &g) {
   int n = int(g.size());
   vector<int> dfn(n, -1), low(n, 0);
   vector<bool> isCut(n, false);
   vector<pair<int, int>> bridges;
   int timer = 0;
   auto dfs = [&](this auto &&self, int u, int p) -> void {
      dfn[u] = low[u] = timer++;
      int child = 0;
      bool skipped = false;   // 只跳过一次回父亲的边，重边就能正确处理
      for (int v : g[u]) {
         if (v == p && !skipped) {
            skipped = true;
            continue;
         }
         if (dfn[v] == -1) {
            child++;
            self(v, u);
            low[u] = min(low[u], low[v]);
            if (p != -1 && low[v] >= dfn[u]) {
               isCut[u] = true;
            }
            if (low[v] > dfn[u]) {
               bridges.push_back({u, v});
            }
         } else {
            low[u] = min(low[u], dfn[v]);
         }
      }
      if (p == -1 && child >= 2) {
         isCut[u] = true;
      }
   };
   for (int i = 0; i < n; i++) {
      if (dfn[i] == -1) {
         dfs(i, -1);
      }
   }
   return {isCut, bridges};
}
$0
// ==== test ====
void solve() {
   int n = 8;
   vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}, {5, 6}, {6, 7}, {6, 7}};
   // 暴力：数连通块，可以去掉一个点或一条边
   auto count = [&](int banV, int banE) {
      vector<vector<int>> h(n);
      for (int i = 0; i < int(edges.size()); i++) {
         auto [u, v] = edges[i];
         if (i != banE && u != banV && v != banV) {
            h[u].push_back(v);
            h[v].push_back(u);
         }
      }
      vector<bool> vis(n, false);
      int c = 0;
      for (int s = 0; s < n; s++) {
         if (s == banV || vis[s]) {
            continue;
         }
         c++;
         auto dfs = [&](this auto &&self, int u) -> void {
            vis[u] = true;
            for (int v : h[u]) {
               if (!vis[v]) {
                  self(v);
               }
            }
         };
         dfs(s);
      }
      return c;
   };
   vector<vector<int>> g(n);
   for (auto [u, v] : edges) {
      g[u].push_back(v);
      g[v].push_back(u);
   }
   auto [isCut, bridges] = cut(g);
   int base = count(-1, -1);
   for (int v = 0; v < n; v++) {
      assert(isCut[v] == (count(v, -1) > base));
   }
   set<pair<int, int>> got;
   for (auto [u, v] : bridges) {
      got.insert({min(u, v), max(u, v)});
   }
   set<pair<int, int>> want;
   for (int i = 0; i < int(edges.size()); i++) {
      if (count(-1, i) > base) {
         want.insert({min(edges[i].first, edges[i].second), max(edges[i].first, edges[i].second)});
      }
   }
   assert(got == want);
   assert(!got.count({6, 7}));   // 重边不是桥
   assert(got.count({2, 3}) && got.count({5, 6}));

   return;
}
