// prefix: pow
// description: 快速幂：算 a 的 b 次方模 mod，O(log b)，底数是负数也行。用法：power(a, b, mod)
// scope: global
// ==== snippet ====
int64 power(int64 a, int64 b, int64 mod) {
   int64 res = 1 % mod;
   a = (a % mod + mod) % mod;   // 底数先归到 [0, mod)
   while (b > 0) {
      if (b & 1) {
         res = res * a % mod;
      }
      a = a * a % mod;
      b >>= 1;
   }
   return res;
}
$0
// ==== test ====
void solve() {
   for (int64 mod : {1LL, 2LL, 7LL, 1000000007LL}) {
      for (int64 a = -5; a <= 5; a++) {
         int64 want = 1 % mod;
         for (int64 b = 0; b <= 20; b++) {
            assert(power(a, b, mod) == want);
            want = (want * a % mod + mod) % mod;
         }
      }
   }
   assert(power(2, 1000000006, 1000000007) == 1);

   return;
}
