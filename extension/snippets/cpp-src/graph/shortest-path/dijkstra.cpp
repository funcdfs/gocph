// prefix: dijkstra
// description: 最短路 Dijkstra：边权都不为负时，算出起点到每个点的最短距离。用法：auto dist = dijkstra(g, s); g[u] 里每项是 {v, w}，到不了的是 LLONG_MAX
// scope: global
// ==== snippet ====
// Dijkstra（堆优化）：g[u] = {{v, w}, ...}，w >= 0；dist[v] 到不了是 LLONG_MAX
vector<int64> dijkstra(const vector<vector<pair<int, int64>>> &g, int s) {
   int n = int(g.size());
   const int64 inf = numeric_limits<int64>::max();
   vector<int64> dist(n, inf);
   priority_queue<pair<int64, int>, vector<pair<int64, int>>, greater<pair<int64, int>>> q;
   dist[s] = 0;
   q.emplace(0, s);
   while (!q.empty()) {
      auto [d, u] = q.top();
      q.pop();
      if (d > dist[u]) {
         continue;
      }
      for (auto [v, w] : g[u]) {
         if (d + w < dist[v]) {
            dist[v] = d + w;
            q.emplace(dist[v], v);
         }
      }
   }
   return dist;
}
$0
// ==== test ====
void solve() {
   int n = 5;
   vector<vector<pair<int, int64>>> g(n);
   vector<array<int, 3>> es = {{0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}, {2, 3, 5}, {3, 0, 7}};
   for (auto [u, v, w] : es) {
      g[u].push_back({v, w});
   }
   auto dist = dijkstra(g, 0);
   assert((dist == vector<int64>{0, 3, 1, 4, LLONG_MAX}));
   // 和 Bellman-Ford 暴力对比
   for (int s = 0; s < n; s++) {
      vector<int64> d(n, LLONG_MAX);
      d[s] = 0;
      for (int k = 0; k < n; k++) {
         for (auto [u, v, w] : es) {
            if (d[u] != LLONG_MAX) {
               d[v] = min(d[v], d[u] + w);
            }
         }
      }
      assert(dijkstra(g, s) == d);
   }

   return;
}
