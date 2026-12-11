// prefix: rotate90
// description: 矩阵顺时针旋转 90°（n 行 m 列变成 m 行 n 列）。要转 180° 就连用两次。用法：auto b = rotate90(a);
// scope: global
// ==== snippet ====
template <class T> vector<vector<T>> rotate90(const vector<vector<T>> &a) {   // 顺时针
   int n = int(a.size()), m = int(a[0].size());
   vector<vector<T>> b(m, vector<T>(n));
   for (int i = 0; i < m; i++) {
      for (int j = 0; j < n; j++) {
         b[i][j] = a[n - 1 - j][i];
      }
   }
   return b;
}
$0
// ==== test ====
void solve() {
   vector<vector<int>> a = {{1, 2, 3}, {4, 5, 6}};
   auto b = rotate90(a);
   assert((b == vector<vector<int>>{{4, 1}, {5, 2}, {6, 3}}));
   assert((rotate90(rotate90(rotate90(b))) == a));

   return;
}
