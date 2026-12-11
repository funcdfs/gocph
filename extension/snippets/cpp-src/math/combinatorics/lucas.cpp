// prefix: lucas
// description: 卢卡斯定理：n、k 特别大（到 1e18）、模数 p 是小质数时算 C(n, k) mod p，O(p log_p n)。用法：lucas(n, k, p)
// scope: global
// ==== snippet ====
int64 lucas(int64 n, int64 k, int64 p) {
   auto small = [&](int64 a, int64 b) -> int64 {   // a、b < p 时的 C(a, b) mod p
      if (b > a) {
         return 0;
      }
      int64 num = 1, den = 1;
      for (int64 i = 0; i < b; i++) {
         num = num * (a - i) % p;
         den = den * (i + 1) % p;
      }
      int64 inv = 1 % p;
      for (int64 e = p - 2; e > 0; e >>= 1) {
         if (e & 1) {
            inv = inv * den % p;
         }
         den = den * den % p;
      }
      return num * inv % p;
   };
   if (k < 0 || k > n) {
      return 0;
   }
   int64 res = 1 % p;
   while (n > 0 || k > 0) {   // 按 p 进制逐位相乘
      res = res * small(n % p, k % p) % p;
      n /= p;
      k /= p;
   }
   return res;
}
$0
// ==== test ====
void solve() {
   for (int64 p : {2LL, 3LL, 5LL, 7LL, 13LL}) {
      vector<vector<int64>> c(200, vector<int64>(200, 0));
      for (int n = 0; n < 200; n++) {
         c[n][0] = 1 % p;
         for (int k = 1; k <= n; k++) {
            c[n][k] = (c[n - 1][k - 1] + c[n - 1][k]) % p;
         }
      }
      for (int n = 0; n < 200; n++) {
         for (int k = -1; k <= min(n + 1, 199); k++) {
            assert(lucas(n, k, p) == (k < 0 || k > n ? 0 : c[n][k]));
         }
      }
   }
   assert(lucas(1000000000000000000LL, 1, 13) == 1000000000000000000LL % 13);

   return;
}
