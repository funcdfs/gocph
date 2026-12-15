// prefix: bellmanFord
// description: 单源最短路 Bellman-Ford：边权可以是负数，还能告诉你从起点能不能走到负环。用法：auto [dist, hasNegCycle] = bellmanFord(n, edges, s); edges 每项是 {u, v, w}，到不了的是 LLONG_MAX
// scope: global
// ==== snippet ====
// Bellman-Ford：O(nm)；hasNegCycle 为真说明从 s 出发能走到负环（此时 dist 没有意义）
pair<vector<int64>, bool> bellmanFord(int n, const vector<tuple<int, int, int64>> &edges, int s) {
   const int64 inf = numeric_limits<int64>::max();
   vector<int64> dist(n, inf);
   dist[s] = 0;
   for (int i = 0; i < n; i++) {   // 最短路最多 n - 1 条边，第 n 轮还能更新就是负环
      bool updated = false;
      for (auto [u, v, w] : edges) {
         if (dist[u] != inf && dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
            updated = true;
         }
      }
      if (!updated) {
         return {dist, false};
      }
   }
   return {dist, true};
}
$0
// ==== test ====
void solve() {
   vector<tuple<int, int, int64>> edges = {{0, 1, 4}, {0, 2, 5}, {1, 2, -3}, {2, 3, 2}, {3, 1, 1}};
   auto [dist, neg] = bellmanFord(5, edges, 0);
   assert(!neg);
   assert((dist == vector<int64>{0, 4, 1, 3, LLONG_MAX}));
   edges.push_back({3, 1, -1});   // 1 -> 2 -> 3 -> 1 总长 -2
   assert(bellmanFord(5, edges, 0).second);
   assert(!bellmanFord(5, edges, 4).second);   // 从 4 走不到负环

   return;
}
