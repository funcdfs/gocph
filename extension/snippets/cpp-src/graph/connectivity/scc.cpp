// prefix: scc
// description: 强连通分量（Tarjan）：把有向图里「互相都能走到」的点归成一组。用法：auto [cnt, comp] = scc(g); comp[u] 是 u 所在组的编号，编号是拓扑序倒过来的
// scope: global
// ==== snippet ====
// 强连通分量：返回 {分量个数, comp}，comp[u] 是 u 的分量编号；先编号的分量是「出不去」的（逆拓扑序）
pair<int, vector<int>> scc(const vector<vector<int>> &g) {
   int n = int(g.size());
   vector<int> dfn(n, -1), low(n, 0), comp(n, -1), stk;
   int timer = 0, cnt = 0;
   auto dfs = [&](this auto &&self, int u) -> void {
      dfn[u] = low[u] = timer++;
      stk.push_back(u);
      for (int v : g[u]) {
         if (dfn[v] == -1) {
            self(v);
            low[u] = min(low[u], low[v]);
         } else if (comp[v] == -1) {   // v 还在栈里
            low[u] = min(low[u], dfn[v]);
         }
      }
      if (low[u] == dfn[u]) {
         while (true) {
            int x = stk.back();
            stk.pop_back();
            comp[x] = cnt;
            if (x == u) {
               break;
            }
         }
         cnt++;
      }
   };
   for (int i = 0; i < n; i++) {
      if (dfn[i] == -1) {
         dfs(i);
      }
   }
   return {cnt, comp};
}
$0
// ==== test ====
void solve() {
   int n = 7;
   vector<vector<int>> g = {{1}, {2}, {0, 3}, {4}, {5}, {3}, {5}};
   auto [cnt, comp] = scc(g);
   assert(cnt == 3);
   // 暴力：传递闭包，互相可达 <=> 同一分量
   vector<vector<bool>> reach(n, vector<bool>(n, false));
   for (int s = 0; s < n; s++) {
      auto dfs = [&](this auto &&self, int u) -> void {
         reach[s][u] = true;
         for (int v : g[u]) {
            if (!reach[s][v]) {
               self(v);
            }
         }
      };
      dfs(s);
   }
   for (int u = 0; u < n; u++) {
      for (int v = 0; v < n; v++) {
         assert((reach[u][v] && reach[v][u]) == (comp[u] == comp[v]));
         if (reach[u][v] && comp[u] != comp[v]) {
            assert(comp[u] > comp[v]);   // 逆拓扑序
         }
      }
   }

   return;
}
