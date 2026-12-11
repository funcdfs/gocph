// prefix: bitCount
// description: 数一数 x 的二进制里有几个 1，x 可以是 int 或 int64（非负）。用法：int c = popcount(uint64(x));
// scope: local
// ==== snippet ====
popcount(uint64(${1:x}))$0
// ==== test ====
void solve() {
   int64 x = (1LL << 40) | 5;
   int c =
      SNIPPET
   ;
   assert(c == 3);

   return;
}
