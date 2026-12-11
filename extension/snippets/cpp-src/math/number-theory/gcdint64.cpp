// prefix: gcdint64
// description: 求两个 int64 的最大公约数。两边类型不同时先转成 int64 再算，不会截断。用法：gcd(int64(a), int64(b))
// scope: local
// ==== snippet ====
gcd(int64(${1:a}), int64(${2:b}))$0
// ==== test ====
void solve() {
   int64 a = 600000000000LL;
   int b = 900000000;
   int64 g =
   SNIPPET
   ;
   assert(g == 300000000LL);

   return;
}
