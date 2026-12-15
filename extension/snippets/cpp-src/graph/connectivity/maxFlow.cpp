// prefix: maxFlow
// description: 最大流（Dinic）：从源点 s 往汇点 t 最多能送多少流量，也能求最小割。用法：MaxFlow<int64> mf(n); mf.addEdge(u, v, cap); auto f = mf.flow(s, t); mf.minCut()[v] 为真说明 v 在 s 一侧
// scope: global
// ==== snippet ====
// 最大流 Dinic：MaxFlow<int64> mf(n); int id = mf.addEdge(u, v, cap); mf.flow(s, t); mf.edgeFlow(id) 是这条边上的流量
template <class T>
struct MaxFlow {
   struct Edge {
      int to = 0;
      T cap = 0;
   };
   int n = 0;
   vector<Edge> e;
   vector<vector<int>> g;
   vector<int> cur, h;

   MaxFlow() {}
   MaxFlow(int n_) { init(n_); }
   void init(int n_) {
      n = n_;
      e.clear();
      g.assign(n, {});
      cur.assign(n, 0);
      h.assign(n, 0);
   }
   int addEdge(int u, int v, T c) {   // 返回边的编号
      g[u].push_back(int(e.size()));
      e.push_back({v, c});
      g[v].push_back(int(e.size()));
      e.push_back({u, 0});
      return int(e.size()) - 2;
   }
   bool bfs(int s, int t) {   // 分层
      h.assign(n, -1);
      queue<int> q;
      h[s] = 0;
      q.push(s);
      while (!q.empty()) {
         int u = q.front();
         q.pop();
         for (int i : g[u]) {
            auto [v, c] = e[i];
            if (c > 0 && h[v] == -1) {
               h[v] = h[u] + 1;
               if (v == t) {
                  return true;
               }
               q.push(v);
            }
         }
      }
      return false;
   }
   T dfs(int u, int t, T f) {   // 多路增广
      if (u == t) {
         return f;
      }
      T r = f;
      for (int &i = cur[u]; i < int(g[u].size()); i++) {
         int j = g[u][i];
         auto [v, c] = e[j];
         if (c > 0 && h[v] == h[u] + 1) {
            T a = dfs(v, t, min(r, c));
            e[j].cap -= a;
            e[j ^ 1].cap += a;
            r -= a;
            if (r == 0) {
               return f;
            }
         }
      }
      return f - r;
   }
   T flow(int s, int t) {
      T ans = 0;
      while (bfs(s, t)) {
         cur.assign(n, 0);
         ans += dfs(s, t, numeric_limits<T>::max());
      }
      return ans;
   }
   vector<bool> minCut() {   // flow 之后调用：true 的点在 s 一侧
      vector<bool> c(n, false);
      for (int i = 0; i < n; i++) {
         c[i] = (h[i] != -1);
      }
      return c;
   }
   T edgeFlow(int id) { return e[id ^ 1].cap; }
};
$0
// ==== test ====
void solve() {
   // CLRS 经典例子，最大流 23
   MaxFlow<int64> mf(6);
   vector<array<int, 3>> es = {{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7}, {3, 5, 20}, {4, 5, 4}};
   vector<int> ids;
   for (auto [u, v, c] : es) {
      ids.push_back(mf.addEdge(u, v, c));
   }
   assert(mf.flow(0, 5) == 23);
   auto side = mf.minCut();
   assert(side[0] && !side[5]);
   int64 cutCap = 0;
   for (int i = 0; i < int(es.size()); i++) {
      auto [u, v, c] = es[i];
      if (side[u] && !side[v]) {
         cutCap += c;
         assert(mf.edgeFlow(ids[i]) == c);
      }
   }
   assert(cutCap == 23);
   vector<int64> net(6, 0);   // 流量守恒
   for (int i = 0; i < int(es.size()); i++) {
      net[es[i][0]] -= mf.edgeFlow(ids[i]);
      net[es[i][1]] += mf.edgeFlow(ids[i]);
   }
   for (int v = 1; v < 5; v++) {
      assert(net[v] == 0);
   }

   return;
}
