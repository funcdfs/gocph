// prefix: floyd
// description: 全源最短路 Floyd：O(n^3) 算出任意两点之间的最短距离，边权可以为负（不能有负环）。用法：d 是 n×n 矩阵，d[i][i] = 0，有边填边权，没边填 LLONG_MAX，然后 floyd(d);
// scope: global
// ==== snippet ====
// Floyd：原地把 d 变成最短距离；LLONG_MAX 表示不连通，做完后 d[i][i] < 0 说明 i 在负环上
void floyd(vector<vector<int64>> &d) {
   int n = int(d.size());
   const int64 inf = numeric_limits<int64>::max();
   for (int k = 0; k < n; k++) {
      for (int i = 0; i < n; i++) {
         if (d[i][k] == inf) {
            continue;
         }
         for (int j = 0; j < n; j++) {
            if (d[k][j] != inf) {
               d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            }
         }
      }
   }

   return;
}
$0
// ==== test ====
void solve() {
   const int64 X = LLONG_MAX;
   vector<vector<int64>> d = {
      {0, 3, X, 7},
      {8, 0, 2, X},
      {5, X, 0, 1},
      {2, X, X, 0},
   };
   floyd(d);
   vector<vector<int64>> want = {
      {0, 3, 5, 6},
      {5, 0, 2, 3},
      {3, 6, 0, 1},
      {2, 5, 7, 0},
   };
   assert(d == want);
   vector<vector<int64>> e = {{0, 1, X}, {X, 0, -2}, {X, X, 0}};
   floyd(e);
   assert(e[0][2] == -1 && e[2][0] == X);

   return;
}
