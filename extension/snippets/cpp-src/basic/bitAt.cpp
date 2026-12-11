// prefix: bitAt
// description: 取出 x 的第 i 位（从 0 数），结果是 0 或者 1。
// scope: local
// ==== snippet ====
((${1:x} >> ${2:i}) & 1)$0
// ==== test ====
void solve() {
   int64 x = (1LL << 40) | 5;
   int i = 40;
   int64 b =
      SNIPPET
   ;
   assert(b == 1 && ((x >> 1) & 1) == 0);

   return;
}
