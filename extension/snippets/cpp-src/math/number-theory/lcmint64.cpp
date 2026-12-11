// prefix: lcmint64
// description: 求两个数的最小公倍数，先转成 int64 再算，两个 int 相乘超范围也不怕。用法：lcm(int64(a), int64(b))
// scope: local
// ==== snippet ====
lcm(int64(${1:a}), int64(${2:b}))$0
// ==== test ====
void solve() {
   int a = 1000000007, b = 998244353;
   int64 l =
   SNIPPET
   ;
   assert(l == 1000000007LL * 998244353LL);

   return;
}
