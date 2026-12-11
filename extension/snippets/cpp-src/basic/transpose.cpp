// prefix: transpose
// description: 矩阵转置：沿着对角线翻一下，原来的列变成行。用法：auto b = transpose(a); b[j][i] == a[i][j]
// scope: global
// ==== snippet ====
template <class T> vector<vector<T>> transpose(const vector<vector<T>> &a) {
   int n = int(a.size()), m = int(a[0].size());
   vector<vector<T>> b(m, vector<T>(n));
   for (int i = 0; i < m; i++) {
      for (int j = 0; j < n; j++) {
         b[i][j] = a[j][i];
      }
   }
   return b;
}
$0
// ==== test ====
void solve() {
   vector<vector<int>> a = {{1, 2, 3}, {4, 5, 6}};
   auto b = transpose(a);
   assert((b == vector<vector<int>>{{1, 4}, {2, 5}, {3, 6}}));

   return;
}
