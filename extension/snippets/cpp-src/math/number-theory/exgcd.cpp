// prefix: exgcd
// description: 扩展欧几里得：返回 g = gcd(a, b)，同时求出 x、y 使 a*x + b*y = g。常用来求逆元、解 ax ≡ c (mod b)。用法：int64 x = 0, y = 0; int64 g = exgcd(a, b, x, y);
// scope: global
// ==== snippet ====
int64 exgcd(int64 a, int64 b, int64 &x, int64 &y) {
   if (b == 0) {
      x = 1;
      y = 0;
      return a;
   }
   int64 g = exgcd(b, a % b, y, x);
   y -= a / b * x;
   return g;
}
$0
// ==== test ====
void solve() {
   for (int64 a = 0; a <= 40; a++) {
      for (int64 b = 0; b <= 40; b++) {
         int64 x = 0, y = 0;
         int64 g = exgcd(a, b, x, y);
         assert(g == gcd(a, b));
         assert(a * x + b * y == g);
      }
   }

   return;
}
