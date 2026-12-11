// prefix: editDist
// description: 编辑距离：把一个字符串改成另一个，最少要插入、删除、替换几次。用法：int d = editDist(s, t); O(nm)
// scope: local
// ==== snippet ====
auto editDist = [](const string &s, const string &t) -> int {
   int n = int(s.size()), m = int(t.size());
   vector<vector<int>> f(n + 1, vector<int>(m + 1, 0));   // f[i][j]：s 前 i 个变成 t 前 j 个
   for (int i = 0; i <= n; i++) {
      f[i][0] = i;
   }
   for (int j = 0; j <= m; j++) {
      f[0][j] = j;
   }
   for (int i = 1; i <= n; i++) {
      for (int j = 1; j <= m; j++) {
         if (s[i - 1] == t[j - 1]) {
            f[i][j] = f[i - 1][j - 1];
         } else {
            f[i][j] = min({f[i - 1][j - 1], f[i - 1][j], f[i][j - 1]}) + 1;   // 替换、删除、插入
         }
      }
   }
   return f[n][m];
};$0
// ==== test ====
void solve() {
   SNIPPET
   assert(editDist("horse", "ros") == 3);
   assert(editDist("intention", "execution") == 5);
   assert(editDist("", "abc") == 3);
   assert(editDist("abc", "abc") == 0);

   return;
}
