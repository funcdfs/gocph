// prefix: reroot
// description: 换根 DP：一次算出「以每个点为根」时的答案。默认例子是每个点到其他所有点的距离之和，换题目时改两个 dfs 里累加的那几行。用法：auto res = reroot(g); res[u] 是以 u 为根的答案
// scope: local
// ==== snippet ====
auto reroot = [](const vector<vector<int>> &g) -> vector<int64> {
   int n = int(g.size());
   vector<int> sz(n, 0);
   vector<int64> down(n, 0), res(n, 0);   // down[u]：u 子树里的点到 u 的距离之和
   auto dfs1 = [&](this auto &&self, int u, int p) -> void {
      sz[u] = 1;
      for (int v : g[u]) {
         if (v != p) {
            self(v, u);
            sz[u] += sz[v];
            down[u] += down[v] + sz[v];
         }
      }
   };
   // up：u 父亲那一侧的点到 u 的距离之和
   auto dfs2 = [&](this auto &&self, int u, int p, int64 up) -> void {
      res[u] = down[u] + up;
      for (int v : g[u]) {
         if (v != p) {
            // 从 u 的答案里去掉 v 的子树，剩下的 n - sz[v] 个点到 v 都要多走一步
            int64 rest = res[u] - down[v] - sz[v];
            self(v, u, rest + n - sz[v]);
         }
      }
   };
   dfs1(0, -1);
   dfs2(0, -1, 0);
   return res;
};$0
// ==== test ====
void solve() {
   SNIPPET
   // 0 - 1, 0 - 2, 1 - 3, 1 - 4, 4 - 5
   vector<vector<int>> g = {{1, 2}, {0, 3, 4}, {0}, {1}, {1, 5}, {4}};
   int n = int(g.size());
   auto res = reroot(g);
   for (int s = 0; s < n; s++) {
      vector<int> dist(n, -1);
      dist[s] = 0;
      queue<int> q;
      q.push(s);
      while (!q.empty()) {
         int u = q.front();
         q.pop();
         for (int v : g[u]) {
            if (dist[v] < 0) {
               dist[v] = dist[u] + 1;
               q.push(v);
            }
         }
      }
      assert(res[s] == accumulate(dist.begin(), dist.end(), int64(0)));
   }

   return;
}
