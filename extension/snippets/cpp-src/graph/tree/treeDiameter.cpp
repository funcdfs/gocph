// prefix: treeDiameter
// description: 树的直径：树上最长的一条路径，返回路径上依次经过的点。用法：auto path = treeDiameter(g); 直径长度（边数）是 path.size() - 1
// scope: global
// ==== snippet ====
// 树的直径：两次 BFS，第一次找离 0 最远的点 a，第二次找离 a 最远的点 b，a 到 b 就是直径
vector<int> treeDiameter(const vector<vector<int>> &g) {
   int n = int(g.size());
   vector<int> pa(n, -1), dist(n, -1);
   auto far = [&](int s) {
      fill(dist.begin(), dist.end(), -1);
      queue<int> q;
      dist[s] = 0;
      pa[s] = -1;
      q.push(s);
      int last = s;
      while (!q.empty()) {
         int u = q.front();
         q.pop();
         last = u;
         for (int v : g[u]) {
            if (dist[v] == -1) {
               dist[v] = dist[u] + 1;
               pa[v] = u;
               q.push(v);
            }
         }
      }
      return last;
   };
   int a = far(0);
   int b = far(a);
   vector<int> path;
   for (int v = b; v != -1; v = pa[v]) {
      path.push_back(v);
   }
   return path;
}
$0
// ==== test ====
void solve() {
   int n = 8;
   vector<int> par = {-1, 0, 0, 1, 3, 2, 5, 6};
   vector<vector<int>> g(n);
   for (int v = 1; v < n; v++) {
      g[v].push_back(par[v]);
      g[par[v]].push_back(v);
   }
   auto path = treeDiameter(g);
   assert(int(path.size()) - 1 == 7);
   for (int i = 0; i + 1 < int(path.size()); i++) {   // 相邻两点有边
      int u = path[i], v = path[i + 1];
      assert(find(g[u].begin(), g[u].end(), v) != g[u].end());
   }
   assert((set<int>{path.front(), path.back()} == set<int>{4, 7}));
   vector<vector<int>> one(1);
   assert((treeDiameter(one) == vector<int>{0}));

   return;
}
