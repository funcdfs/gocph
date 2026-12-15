// prefix: tsp
// description: 旅行商问题：从 0 号点出发，每个点恰好走一次，最后回到 0 号点，总长度最小是多少，O(2^n * n^2)，n 在 20 左右。用法：int64 best = tsp(cost); cost[u][v] 是 u 到 v 的长度
// scope: local
// ==== snippet ====
auto tsp = [](const vector<vector<int64>> &cost) -> int64 {
   int n = int(cost.size());
   if (n == 1) {
      return 0;
   }
   const int64 INF = LLONG_MAX / 4;
   // f[mask][u]：走过的点集是 mask、现在停在 u 时的最短长度（起点是 0）
   vector<vector<int64>> f(1 << n, vector<int64>(n, INF));
   f[1][0] = 0;
   for (int mask = 1; mask < (1 << n); mask++) {
      for (int u = 0; u < n; u++) {
         if (!(mask >> u & 1) || f[mask][u] == INF) {
            continue;
         }
         for (int v = 0; v < n; v++) {
            if (!(mask >> v & 1)) {
               int nm = mask | (1 << v);
               f[nm][v] = min(f[nm][v], f[mask][u] + cost[u][v]);
            }
         }
      }
   }
   int64 res = INF;
   for (int u = 1; u < n; u++) {
      res = min(res, f[(1 << n) - 1][u] + cost[u][0]);
   }
   return res;
};$0
// ==== test ====
void solve() {
   SNIPPET
   vector<vector<int64>> cost = {{0, 10, 15, 20}, {5, 0, 9, 10}, {6, 13, 0, 12}, {8, 8, 9, 0}};
   int n = int(cost.size());
   vector<int> p(n - 1, 0);
   iota(p.begin(), p.end(), 1);
   int64 want = LLONG_MAX;
   do {
      int64 len = cost[0][p[0]] + cost[p.back()][0];
      for (int i = 0; i + 1 < n - 1; i++) {
         len += cost[p[i]][p[i + 1]];
      }
      want = min(want, len);
   } while (next_permutation(p.begin(), p.end()));
   assert(tsp(cost) == want && want == 35);
   assert(tsp({{0}}) == 0);

   return;
}
