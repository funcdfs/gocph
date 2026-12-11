// prefix: bfs
// description: 宽度优先搜索：算出从起点出发到每个点最少走几步（每条边长度都是 1）。用法：auto dist = bfs(g, s); 走不到的是 -1
// scope: global
// ==== snippet ====
// BFS 最短步数：dist[v] 是 s 到 v 最少几条边，到不了是 -1
vector<int> bfs(const vector<vector<int>> &g, int s) {
   int n = int(g.size());
   vector<int> dist(n, -1);
   queue<int> q;
   dist[s] = 0;
   q.push(s);
   while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int v : g[u]) {
         if (dist[v] == -1) {
            dist[v] = dist[u] + 1;
            q.push(v);
         }
      }
   }
   return dist;
}
$0
// ==== test ====
void solve() {
   vector<vector<int>> g = {{1, 2}, {0, 3}, {0, 3}, {1, 2, 4}, {3}, {}};
   assert((bfs(g, 0) == vector<int>{0, 1, 1, 2, 3, -1}));
   assert((bfs(g, 4) == vector<int>{3, 2, 2, 1, 0, -1}));

   return;
}
