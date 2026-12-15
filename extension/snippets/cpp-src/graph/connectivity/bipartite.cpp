// prefix: bipartite
// description: 二分图判定：能不能把点涂成两种颜色，让每条边两端颜色不同。用法：auto color = bipartite(g); 能涂返回每个点的颜色 0/1，不能返回空数组
// scope: global
// ==== snippet ====
// 二分图染色（BFS）：返回每个点的颜色 0/1；有奇环时返回空数组
vector<int> bipartite(const vector<vector<int>> &g) {
   int n = int(g.size());
   vector<int> color(n, -1);
   for (int s = 0; s < n; s++) {
      if (color[s] != -1) {
         continue;
      }
      color[s] = 0;
      queue<int> q;
      q.push(s);
      while (!q.empty()) {
         int u = q.front();
         q.pop();
         for (int v : g[u]) {
            if (color[v] == -1) {
               color[v] = color[u] ^ 1;
               q.push(v);
            } else if (color[v] == color[u]) {
               return {};
            }
         }
      }
   }
   return color;
}
$0
// ==== test ====
void solve() {
   vector<vector<int>> g = {{1, 3}, {0, 2}, {1, 3}, {2, 0}, {5}, {4}};
   auto color = bipartite(g);
   assert(int(color.size()) == 6);
   for (int u = 0; u < 6; u++) {
      for (int v : g[u]) {
         assert(color[u] != color[v]);
      }
   }
   vector<vector<int>> tri = {{1, 2}, {0, 2}, {0, 1}};
   assert(bipartite(tri).empty());

   return;
}
