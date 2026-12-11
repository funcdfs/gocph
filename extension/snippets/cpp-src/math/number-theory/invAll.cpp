// prefix: invAll
// description: 线性求逆元：O(n) 算出 1..n 每个数模质数 p 的逆元（模 p 意义下的倒数）。要求 n < p。用法：auto inv = invAll(n, p);
// scope: global
// ==== snippet ====
vector<int64> invAll(int n, int64 p) {
   vector<int64> inv(n + 1, 0);
   if (n >= 1) {
      inv[1] = 1;
   }
   for (int i = 2; i <= n; i++) {
      inv[i] = (p - p / i) * inv[p % i] % p;
   }
   return inv;
}
$0
// ==== test ====
void solve() {
   for (int64 p : {2LL, 3LL, 13LL, 1000000007LL}) {
      int n = int(min<int64>(p - 1, 1000));
      auto inv = invAll(n, p);
      for (int i = 1; i <= n; i++) {
         assert(i * inv[i] % p == 1);
      }
   }

   return;
}
