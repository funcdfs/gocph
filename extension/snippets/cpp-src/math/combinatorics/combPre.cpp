// prefix: combPre
// description: 预处理阶乘和阶乘逆元表（模质数 p），之后每次 C(n, k)、A(n, k) 都是 O(1)，查询多时用。用法：Comb comb(n, p); comb.C(n, k); comb.A(n, k); comb.fact[i]
// scope: global
// ==== snippet ====
struct Comb {
   int64 mod = 1;
   vector<int64> fact, invFact;   // 阶乘、阶乘的逆元

   Comb() {}
   Comb(int n, int64 p) { init(n, p); }   // Comb comb(n, p);  n 要小于 p
   void init(int n, int64 p) {
      mod = p;
      fact.assign(n + 1, 1 % p);
      invFact.assign(n + 1, 1 % p);
      for (int i = 1; i <= n; i++) {
         fact[i] = fact[i - 1] * i % p;
      }
      invFact[n] = power(fact[n], p - 2);
      for (int i = n; i > 0; i--) {
         invFact[i - 1] = invFact[i] * i % p;
      }

      return;
   }
   int64 power(int64 a, int64 b) const {
      int64 res = 1 % mod;
      for (a %= mod; b > 0; b >>= 1) {
         if (b & 1) {
            res = res * a % mod;
         }
         a = a * a % mod;
      }
      return res;
   }
   int64 C(int n, int k) const {   // 组合数：n 个里挑 k 个
      if (k < 0 || k > n) {
         return 0;
      }
      return fact[n] * invFact[k] % mod * invFact[n - k] % mod;
   }
   int64 A(int n, int k) const {   // 排列数：n 个里挑 k 个排成一排
      if (k < 0 || k > n) {
         return 0;
      }
      return fact[n] * invFact[n - k] % mod;
   }
};
$0
// ==== test ====
void solve() {
   int64 p = 998244353;
   int n = 300;
   Comb comb(n, p);
   vector<vector<int64>> c(n + 1, vector<int64>(n + 1, 0));
   for (int i = 0; i <= n; i++) {
      c[i][0] = 1;
      for (int j = 1; j <= i; j++) {
         c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % p;
      }
   }
   for (int i = 0; i <= n; i++) {
      for (int j = -1; j <= i + 1; j++) {
         assert(comb.C(i, j) == (j < 0 || j > i ? 0 : c[i][j]));
      }
      assert(comb.fact[i] * comb.invFact[i] % p == 1);
   }
   assert(comb.A(5, 2) == 20 && comb.A(5, 6) == 0);

   return;
}
