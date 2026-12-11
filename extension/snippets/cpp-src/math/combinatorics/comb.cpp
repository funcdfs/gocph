// prefix: comb
// description: 组合数 C(n, k) 的精确值（不取模），从 n 个里挑 k 个有几种挑法；结果放得进 int64 就能算对（n ≤ 66 一定没问题）。用法：comb(n, k)
// scope: global
// ==== snippet ====
int64 comb(int64 n, int64 k) {
   if (k < 0 || k > n) {
      return 0;
   }
   k = min(k, n - k);
   int64 res = 1;
   for (int64 i = 1; i <= k; i++) {
      res = int64(__extension__((__int128)res * (n - k + i) / i));   // 每一步都是整数 C(n-k+i, i)，乘法先放大防溢出
   }
   return res;
}
$0
// ==== test ====
void solve() {
   vector<vector<int64>> c(67, vector<int64>(67, 0));
   for (int n = 0; n <= 66; n++) {
      c[n][0] = 1;
      for (int k = 1; k <= n; k++) {
         c[n][k] = c[n - 1][k - 1] + c[n - 1][k];
      }
   }
   for (int n = 0; n <= 66; n++) {
      for (int k = -1; k <= n + 1; k++) {
         int64 want = k < 0 || k > n ? 0 : c[n][k];
         assert(comb(n, k) == want);
      }
   }

   return;
}
