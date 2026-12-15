// prefix: xorBasis
// description: 线性基：塞进一堆非负数，能回答「挑若干个异或，最大能得到多少」「某个数能不能异或出来」。用法：XorBasis xb; xb.insert(x); xb.maxXor(); xb.contains(x)
// scope: global
// ==== snippet ====
struct XorBasis {
   static constexpr int B = 63;
   array<int64, B> b{};   // b[i]：最高位是第 i 位的基，没有就是 0

   bool insert(int64 x) {   // 能被已有的数异或出来就返回 false
      for (int i = B - 1; i >= 0; i--) {
         if ((x >> i & 1) == 0) {
            continue;
         }
         if (b[i] == 0) {
            b[i] = x;
            return true;
         }
         x ^= b[i];
      }
      return false;
   }
   int64 maxXor() const {
      int64 res = 0;
      for (int i = B - 1; i >= 0; i--) {
         res = max(res, res ^ b[i]);
      }
      return res;
   }
   bool contains(int64 x) const {
      for (int i = B - 1; i >= 0; i--) {
         if ((x >> i & 1) != 0) {
            x ^= b[i];
         }
      }
      return x == 0;
   }
};
$0
// ==== test ====
void solve() {
   mt19937 rng(12345);
   for (int round = 0; round < 50; round++) {
      int n = int(rng() % 8) + 1;
      vector<int64> a(n);
      XorBasis xb;
      for (auto &x : a) {
         x = int64(rng() % 64);
         xb.insert(x);
      }
      set<int64> reach;   // 暴力：所有子集的异或
      for (int mask = 0; mask < (1 << n); mask++) {
         int64 v = 0;
         for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
               v ^= a[i];
            }
         }
         reach.insert(v);
      }
      assert(xb.maxXor() == *reach.rbegin());
      for (int64 v = 0; v < 64; v++) {
         assert(xb.contains(v) == (reach.count(v) > 0));
      }
   }
   XorBasis big;
   assert(big.insert(int64(1) << 62) && !big.insert(int64(1) << 62));
   assert(big.maxXor() == int64(1) << 62);

   return;
}
