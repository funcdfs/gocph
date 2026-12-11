// prefix: catalan
// description: 卡特兰数第 n 项模质数 p（要求 2n < p）：合法括号序列数、出栈序列数、n 个节点的二叉树个数都是它。用法：catalan(n, p)
// scope: global
// ==== snippet ====
int64 catalan(int64 n, int64 p) {   // C(2n, n) / (n + 1) = (2n)! / (n! * (n+1)!)
   int64 num = 1, den = 1;
   for (int64 i = 1; i <= n; i++) {
      num = num * ((n + i) % p) % p;   // (n+1) * ... * (2n) = (2n)! / n!
      den = den * (i % p) % p;
   }
   den = den * ((n + 1) % p) % p;
   int64 inv = 1 % p;
   for (int64 e = p - 2; e > 0; e >>= 1) {
      if (e & 1) {
         inv = inv * den % p;
      }
      den = den * den % p;
   }
   return num * inv % p;
}
$0
// ==== test ====
void solve() {
   int64 p = 1000000007;
   vector<int64> c(60, 0);   // c[n+1] = Σ c[i] * c[n-i]
   c[0] = 1;
   for (int n = 1; n < 60; n++) {
      for (int i = 0; i < n; i++) {
         c[n] = (c[n] + c[i] * c[n - 1 - i]) % p;
      }
   }
   for (int n = 0; n < 60; n++) {
      assert(catalan(n, p) == c[n]);
   }
   assert(catalan(3, 1000000007) == 5 && catalan(10, 998244353) == 16796);

   return;
}
