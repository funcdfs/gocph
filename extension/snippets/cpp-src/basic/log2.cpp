// prefix: log2
// description: x 的最高位在第几位，也就是向下取整的 log2(x)；x = 0 时得到 -1。
// scope: local
// ==== snippet ====
(int(bit_width(uint64(${1:x}))) - 1)$0
// ==== test ====
void solve() {
   int64 x = 1000;
   int k =
      SNIPPET
   ;
   assert(k == 9);

   return;
}
