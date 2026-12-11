// prefix: combMod
// description: 组合数 C(n, k) 模质数 p，O(k + log p)，只算几次时用；查询多用 combPre，n 很大 p 很小用 lucas。要求 k < p。用法：combMod(n, k, p)
// scope: global
// ==== snippet ====
int64 combMod(int64 n, int64 k, int64 p) {
   if (k < 0 || k > n) {
      return 0;
   }
   int64 num = 1, den = 1;   // 分子、分母
   for (int64 i = 0; i < k; i++) {
      num = num * ((n - i) % p) % p;
      den = den * ((i + 1) % p) % p;
   }
   int64 inv = 1 % p;   // den 的逆元：den^(p-2)
   for (int64 b = p - 2; b > 0; b >>= 1) {
      if (b & 1) {
         inv = inv * den % p;
      }
      den = den * den % p;
   }
   return num * inv % p;
}
$0
// ==== test ====
void solve() {
   for (int64 p : {1000000007LL, 998244353LL, 101LL}) {
      vector<vector<int64>> c(101, vector<int64>(101, 0));
      for (int n = 0; n <= 100; n++) {
         c[n][0] = 1 % p;
         for (int k = 1; k <= n; k++) {
            c[n][k] = (c[n - 1][k - 1] + c[n - 1][k]) % p;
         }
      }
      for (int n = 0; n <= 100; n++) {
         for (int k = -1; k <= min(n + 1, 100); k++) {
            int64 want = k < 0 || k > n ? 0 : c[n][k];
            if (k < p) {
               assert(combMod(n, k, p) == want);
            }
         }
      }
   }

   return;
}
