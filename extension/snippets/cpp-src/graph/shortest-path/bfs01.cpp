// prefix: bfs01
// description: 0-1 BFS：边长只有 0 和 1 的最短路，用双端队列代替堆，O(n + m)。用法：auto dist = bfs01(g, s); g[u] 里每项是 {v, w}，到不了的是 INT_MAX
// scope: global
// ==== snippet ====
// 0-1 BFS：边长 0 放队头，边长 1 放队尾；dist[v] 到不了是 INT_MAX
vector<int> bfs01(const vector<vector<pair<int, int>>> &g, int s) {
   int n = int(g.size());
   vector<int> dist(n, numeric_limits<int>::max());
   deque<int> q;
   dist[s] = 0;
   q.push_back(s);
   while (!q.empty()) {
      int u = q.front();
      q.pop_front();
      for (auto [v, w] : g[u]) {
         if (dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
            if (w == 0) {
               q.push_front(v);
            } else {
               q.push_back(v);
            }
         }
      }
   }
   return dist;
}
$0
// ==== test ====
void solve() {
   vector<vector<pair<int, int>>> g(5);
   vector<array<int, 3>> es = {{0, 1, 1}, {0, 2, 0}, {2, 1, 0}, {1, 3, 1}, {2, 3, 1}, {3, 0, 0}};
   for (auto [u, v, w] : es) {
      g[u].push_back({v, w});
   }
   assert((bfs01(g, 0) == vector<int>{0, 0, 0, 1, INT_MAX}));
   assert((bfs01(g, 3) == vector<int>{0, 0, 0, 0, INT_MAX}));

   return;
}
