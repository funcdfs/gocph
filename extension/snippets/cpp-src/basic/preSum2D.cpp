// prefix: preSum2D
// description: 二维前缀和：预处理一次，之后任何矩形的和都能一步算出来。行 [x1, x2)、列 [y1, y2) 的和 = s[x2][y2] - s[x1][y2] - s[x2][y1] + s[x1][y1]
// scope: local
// ==== snippet ====
vector<vector<int64>> ${1:s}(${2:g}.size() + 1, vector<int64>(${2:g}[0].size() + 1, 0));
for (int i = 0; i < int(${2:g}.size()); i++) {
   for (int j = 0; j < int(${2:g}[0].size()); j++) {
      ${1:s}[i + 1][j + 1] = ${1:s}[i + 1][j] + ${1:s}[i][j + 1] - ${1:s}[i][j] + ${2:g}[i][j];
   }
}
$0
// ==== test ====
void solve() {
   vector<vector<int>> g = {{1, 2, 3}, {4, 5, 6}};
   SNIPPET
   assert(s[2][3] == 21);
   assert(s[2][3] - s[0][3] - s[2][1] + s[0][1] == 16);   // 列 1..2
   assert(s[2][2] - s[1][2] - s[2][1] + s[1][1] == 5);

   return;
}
