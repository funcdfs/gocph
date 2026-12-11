// prefix: stirling2
// description: 第二类斯特林数 S(n, k) 模质数 p（要求 k < p）：n 个不同的球放进 k 个相同的盒子、盒子都不空的方法数，O(k log n)。用法：stirling2(n, k, p)
// scope: global
// ==== snippet ====
int64 stirling2(int64 n, int64 k, int64 p) {   // S(n, k) = Σ (-1)^(k-i) * i^n / (i! * (k-i)!)
   if (k < 0 || k > n) {
      return 0;
   }
   auto power = [&](int64 a, int64 b) -> int64 {
      int64 res = 1 % p;
      for (a %= p; b > 0; b >>= 1) {
         if (b & 1) {
            res = res * a % p;
         }
         a = a * a % p;
      }
      return res;
   };
   vector<int64> invFact(k + 1, 1 % p);
   int64 fk = 1 % p;
   for (int64 i = 1; i <= k; i++) {
      fk = fk * i % p;
   }
   invFact[k] = power(fk, p - 2);
   for (int64 i = k; i > 0; i--) {
      invFact[i - 1] = invFact[i] * i % p;
   }
   int64 res = 0;
   for (int64 i = 0; i <= k; i++) {
      int64 t = power(i, n) * invFact[i] % p * invFact[k - i] % p;
      res = (k - i) % 2 == 0 ? (res + t) % p : (res - t + p) % p;
   }
   return res;
}
$0
// ==== test ====
void solve() {
   int64 p = 998244353;
   int m = 40;
   vector<vector<int64>> s(m + 1, vector<int64>(m + 1, 0));   // S(n, k) = S(n-1, k-1) + k * S(n-1, k)
   s[0][0] = 1;
   for (int n = 1; n <= m; n++) {
      for (int k = 1; k <= n; k++) {
         s[n][k] = (s[n - 1][k - 1] + k * s[n - 1][k]) % p;
      }
   }
   for (int n = 0; n <= m; n++) {
      for (int k = -1; k <= n + 1; k++) {
         assert(stirling2(n, k, p) == (k < 0 || k > n ? 0 : s[n][k]));
      }
   }
   assert(stirling2(4, 2, 1000000007) == 7);

   return;
}
