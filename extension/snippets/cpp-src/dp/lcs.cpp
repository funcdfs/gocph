// prefix: lcs
// description: 最长公共子序列：两个字符串都含有、且顺序不变的最长的那一段，返回它的长度。用法：int len = lcs(s, t); O(nm)
// scope: local
// ==== snippet ====
auto lcs = [](const string &s, const string &t) -> int {
   int n = int(s.size()), m = int(t.size());
   vector<vector<int>> f(n + 1, vector<int>(m + 1, 0));   // f[i][j]：s 前 i 个和 t 前 j 个的答案
   for (int i = 0; i < n; i++) {
      for (int j = 0; j < m; j++) {
         if (s[i] == t[j]) {
            f[i + 1][j + 1] = f[i][j] + 1;
         } else {
            f[i + 1][j + 1] = max(f[i][j + 1], f[i + 1][j]);
         }
      }
   }
   return f[n][m];
};$0
// ==== test ====
void solve() {
   SNIPPET
   assert(lcs("abcde", "ace") == 3);
   assert(lcs("abc", "def") == 0);
   assert(lcs("", "abc") == 0);
   assert(lcs("AGGTAB", "GXTXAYB") == 4);

   return;
}
