// prefix: longestPalSubseq
// description: 最长回文子序列：只看顺序、不要求连续，挑出最长的一段正着读和倒着读一样，返回长度。用法：int len = longestPalSubseq(s); O(n^2)
// scope: local
// ==== snippet ====
auto longestPalSubseq = [](const string &s) -> int {
   int n = int(s.size());
   if (n == 0) {
      return 0;
   }
   vector<vector<int>> f(n, vector<int>(n, 0));   // f[i][j]：s[i..j] 的答案
   for (int i = n - 1; i >= 0; i--) {
      f[i][i] = 1;
      for (int j = i + 1; j < n; j++) {
         if (s[i] == s[j]) {
            f[i][j] = f[i + 1][j - 1] + 2;
         } else {
            f[i][j] = max(f[i + 1][j], f[i][j - 1]);
         }
      }
   }
   return f[0][n - 1];
};$0
// ==== test ====
void solve() {
   SNIPPET
   assert(longestPalSubseq("bbbab") == 4);
   assert(longestPalSubseq("cbbd") == 2);
   assert(longestPalSubseq("a") == 1);
   assert(longestPalSubseq("") == 0);
   assert(longestPalSubseq("character") == 5);

   return;
}
