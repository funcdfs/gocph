// prefix: kruskal
// description: 最小生成树 Kruskal：用最小的总边权把所有点连起来。用法：auto w = kruskal(n, edges); edges 每项是 {u, v, w}，图不连通时返回 -1
// scope: global
// ==== snippet ====
// Kruskal：边按权从小到大，用并查集判断是否已连通；不连通返回 -1
int64 kruskal(int n, vector<tuple<int, int, int64>> edges) {
   sort(edges.begin(), edges.end(), [](const auto &a, const auto &b) { return get<2>(a) < get<2>(b); });
   vector<int> f(n);
   iota(f.begin(), f.end(), 0);
   auto find = [&](int x) {
      while (x != f[x]) {
         x = f[x] = f[f[x]];
      }
      return x;
   };
   int64 sum = 0;
   int cnt = 0;
   for (auto [u, v, w] : edges) {
      int a = find(u), b = find(v);
      if (a != b) {
         f[a] = b;
         sum += w;
         cnt++;
      }
   }
   return cnt == n - 1 ? sum : -1;
}
$0
// ==== test ====
void solve() {
   vector<tuple<int, int, int64>> edges = {{0, 1, 4}, {0, 2, 3}, {1, 2, 1}, {1, 3, 2}, {2, 3, 4}, {3, 4, 2}, {2, 4, 6}};
   assert(kruskal(5, edges) == 8);
   // 暴力：枚举 n - 1 条边的子集，能连通的取最小
   int m = int(edges.size());
   int64 best = -1;
   for (int mask = 0; mask < (1 << m); mask++) {
      if (__builtin_popcount(uint32(mask)) != 4) {
         continue;
      }
      vector<int> f(5);
      iota(f.begin(), f.end(), 0);
      auto find = [&](this auto &&self, int x) -> int { return f[x] == x ? x : f[x] = self(f[x]); };
      int64 sum = 0;
      int comps = 5;
      for (int i = 0; i < m; i++) {
         if (mask >> i & 1) {
            auto [u, v, w] = edges[i];
            if (find(u) != find(v)) {
               f[find(u)] = find(v);
               comps--;
            }
            sum += w;
         }
      }
      if (comps == 1 && (best == -1 || sum < best)) {
         best = sum;
      }
   }
   assert(best == 8);
   assert(kruskal(4, {{0, 1, 1}, {2, 3, 1}}) == -1);

   return;
}
