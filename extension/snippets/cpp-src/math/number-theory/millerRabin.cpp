// prefix: millerRabin
// description: 大数质数判定 + 质因数分解（Miller-Rabin + Pollard-Rho），int64 范围内结果一定正确。用法：isPrime64(n)；auto fs = factorizeBig(n); 得到 map<质因子, 次数>
// scope: global
// ==== snippet ====
__extension__ typedef unsigned __int128 uint128;
uint64 mulMod64(uint64 a, uint64 b, uint64 m) { return uint64(uint128(a) * b % m); }
uint64 powMod64(uint64 a, uint64 b, uint64 m) {
   uint64 res = 1 % m;
   a %= m;
   while (b > 0) {
      if (b & 1) {
         res = mulMod64(res, a, m);
      }
      a = mulMod64(a, a, m);
      b >>= 1;
   }
   return res;
}
bool isPrime64(int64 n) {
   if (n < 2) {
      return false;
   }
   for (int64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
      if (n % p == 0) {
         return n == p;
      }
   }
   uint64 un = uint64(n), d = un - 1;
   int s = 0;
   while (d % 2 == 0) {
      d /= 2;
      s++;
   }
   // 这 7 个底数对 int64 范围不会误判
   for (uint64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
      uint64 x = powMod64(a % un, d, un);
      if (x == 0 || x == 1 || x == un - 1) {
         continue;
      }
      bool ok = false;
      for (int i = 1; i < s; i++) {
         x = mulMod64(x, x, un);
         if (x == un - 1) {
            ok = true;
            break;
         }
      }
      if (!ok) {
         return false;
      }
   }
   return true;
}
int64 pollardRho(int64 n) {   // 找 n 的一个非平凡因子，n 是大于 1 的合数
   if (n % 2 == 0) {
      return 2;
   }
   uint64 un = uint64(n);
   for (uint64 c = 1;; c++) {
      uint64 x = 2, y = 2, d = 1;
      auto f = [&](uint64 v) { return (mulMod64(v, v, un) + c) % un; };
      while (d == 1) {
         x = f(x);
         y = f(f(y));   // y 每次走两步
         d = gcd(x > y ? x - y : y - x, un);
      }
      if (d != un) {
         return int64(d);
      }
   }
}
void factorizeBig(int64 n, map<int64, int> &res) {
   if (n <= 1) {
      return;
   }
   if (isPrime64(n)) {
      res[n]++;
      return;
   }
   int64 d = pollardRho(n);
   factorizeBig(d, res);
   factorizeBig(n / d, res);

   return;
}
map<int64, int> factorizeBig(int64 n) {
   map<int64, int> res;
   factorizeBig(n, res);
   return res;
}
$0
// ==== test ====
void solve() {
   for (int64 x = -5; x <= 3000; x++) {
      bool want = x >= 2;
      for (int64 d = 2; d * d <= x; d++) {
         if (x % d == 0) {
            want = false;
         }
      }
      assert(isPrime64(x) == want);
   }
   assert(isPrime64(1000000007) && isPrime64(998244353) && isPrime64(1000000000000000003LL));
   assert(!isPrime64(3215031751LL) && !isPrime64(1000000007LL * 998244353LL));
   for (int64 x = 1; x <= 3000; x++) {
      int64 prod = 1;
      for (auto [p, c] : factorizeBig(x)) {
         assert(isPrime64(p));
         for (int i = 0; i < c; i++) {
            prod *= p;
         }
      }
      assert(prod == x);
   }
   auto fs = factorizeBig(1000000007LL * 998244353LL);
   assert((fs == map<int64, int>{{998244353, 1}, {1000000007, 1}}));
   fs = factorizeBig(int64(1) << 62);
   assert((fs == map<int64, int>{{2, 62}}));
   fs = factorizeBig(999999999999999989LL);
   assert(fs.size() == 1 && fs.begin()->second == 1);

   return;
}
