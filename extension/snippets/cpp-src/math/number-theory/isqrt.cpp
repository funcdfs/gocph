// prefix: isqrt
// description: 整数平方根：返回 ⌊√x⌋，x 到 int64 上限都准（直接 sqrt 可能差 1）。用法：isqrt(x)
// scope: global
// ==== snippet ====
int64 isqrt(int64 x) {
   int64 r = int64(sqrtl((long double)x));
   while (r > 0 && r > x / r) {   // r * r > x，用除法防溢出
      r--;
   }
   while ((r + 1) <= x / (r + 1)) {   // (r + 1)^2 <= x
      r++;
   }
   return r;
}
$0
// ==== test ====
void solve() {
   for (int64 x = 0; x <= 10000; x++) {
      int64 r = 0;
      while ((r + 1) * (r + 1) <= x) {
         r++;
      }
      assert(isqrt(x) == r);
   }
   int64 big = numeric_limits<int64>::max();
   assert(isqrt(big) == 3037000499LL);
   assert(isqrt(3037000499LL * 3037000499LL) == 3037000499LL);
   assert(isqrt(3037000499LL * 3037000499LL - 1) == 3037000498LL);

   return;
}
