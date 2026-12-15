// prefix: sievePhi
// description: 欧拉函数表：phi[x] 是 1..x 里和 x 互质的数的个数，一次算出 1..n 全部。用法：auto phi = sievePhi(n);
// scope: global
// ==== snippet ====
vector<int> sievePhi(int n) {
   vector<int> phi(n + 1);
   iota(phi.begin(), phi.end(), 0);
   for (int i = 2; i <= n; i++) {
      if (phi[i] == i) {   // 还没动过，说明 i 是质数
         for (int j = i; j <= n; j += i) {
            phi[j] -= phi[j] / i;
         }
      }
   }
   return phi;
}
$0
// ==== test ====
void solve() {
   int n = 300;
   auto phi = sievePhi(n);
   for (int x = 1; x <= n; x++) {
      int cnt = 0;
      for (int y = 1; y <= x; y++) {
         cnt += gcd(x, y) == 1;
      }
      assert(phi[x] == cnt);
   }

   return;
}
