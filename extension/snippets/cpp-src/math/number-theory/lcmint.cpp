// prefix: lcmint
// description: 求两个 int 的最小公倍数，用标准库 std::lcm。结果可能超 int 时改用 lcmint64。用法：lcm(a, b)
// scope: local
// ==== snippet ====
lcm(${1:a}, ${2:b})$0
// ==== test ====
void solve() {
   int a = 4, b = 6;
   int l =
   SNIPPET
   ;
   assert(l == 12);
   assert(lcm(0, 5) == 0);

   return;
}
