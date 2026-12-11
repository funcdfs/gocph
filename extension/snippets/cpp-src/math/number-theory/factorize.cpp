// prefix: factorize
// description: 试除法分解质因数，O(√x)，返回 (质因子, 次数) 列表，质因子从小到大。数很大用 millerRabin 里的 factorizeBig。用法：auto fs = factorize(x);
// scope: global
// ==== snippet ====
vector<pair<int64, int>> factorize(int64 x) {
   vector<pair<int64, int>> res;
   for (int64 d = 2; d * d <= x; d++) {
      if (x % d == 0) {
         int cnt = 0;
         while (x % d == 0) {
            x /= d;
            cnt++;
         }
         res.emplace_back(d, cnt);
      }
   }
   if (x > 1) {
      res.emplace_back(x, 1);
   }
   return res;
}
$0
// ==== test ====
void solve() {
   for (int64 x = 1; x <= 2000; x++) {
      int64 prod = 1, last = 1;
      for (auto [p, c] : factorize(x)) {
         assert(p > last && c > 0);
         for (int64 q = 2; q * q <= p; q++) {
            assert(p % q != 0);
         }
         for (int i = 0; i < c; i++) {
            prod *= p;
         }
         last = p;
      }
      assert(prod == x);
   }
   auto fs = factorize(360);
   assert((fs == vector<pair<int64, int>>{{2, 3}, {3, 2}, {5, 1}}));

   return;
}
