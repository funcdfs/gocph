// prefix: treePath
// description: 树上 u 到 v 的简单路径：返回路径上依次经过的点（包括 u 和 v），O(n)。用法：auto path = treePath(g, u, v); 想逐个处理两点之间的点时用它
// scope: global
// ==== snippet ====
// 从 u 出发 BFS 记下父亲，再从 v 沿父亲走回 u
vector<int> treePath(const vector<vector<int>> &g, int u, int v) {
   int n = int(g.size());
   vector<int> pa(n, -2);
   queue<int> q;
   pa[u] = -1;
   q.push(u);
   while (!q.empty()) {
      int x = q.front();
      q.pop();
      for (int y : g[x]) {
         if (pa[y] == -2) {
            pa[y] = x;
            q.push(y);
         }
      }
   }
   vector<int> path;
   for (int x = v; x != -1; x = pa[x]) {
      path.push_back(x);
   }
   reverse(path.begin(), path.end());
   return path;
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
   assert((treePath(g, 3, 6) == vector<int>{3, 1, 0, 2, 5, 6}));
   assert((treePath(g, 4, 1) == vector<int>{4, 1}));
   assert((treePath(g, 2, 2) == vector<int>{2}));

   return;
}
