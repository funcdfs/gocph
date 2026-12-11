// prefix: div
// description: 下取整除法和上取整除法，负数也能算对（C++ 的 / 是向零取整）。用法：floorDiv(x, y)、ceilDiv(x, y)
// scope: global
// ==== snippet ====
int64 floorDiv(int64 x, int64 y) {   // 向下取整 ⌊x / y⌋
   assert(y != 0);
   if (y < 0) {
      x = -x;
      y = -y;
   }
   if (x >= 0) {
      return x / y;
   }
   return (x + 1) / y - 1;
}
int64 ceilDiv(int64 x, int64 y) {   // 向上取整 ⌈x / y⌉
   assert(y != 0);
   if (y < 0) {
      x = -x;
      y = -y;
   }
   if (x <= 0) {
      return x / y;
   }
   return (x - 1) / y + 1;
}
$0
// ==== test ====
void solve() {
   for (int64 x = -30; x <= 30; x++) {
      for (int64 y = -7; y <= 7; y++) {
         if (y == 0) {
            continue;
         }
         float64 q = float64(x) / float64(y);
         assert(floorDiv(x, y) == int64(floor(q)));
         assert(ceilDiv(x, y) == int64(ceil(q)));
      }
   }

   return;
}
