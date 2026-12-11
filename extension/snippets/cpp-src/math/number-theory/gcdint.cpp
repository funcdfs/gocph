// prefix: gcdint
// description: 求两个 int 的最大公约数，直接用标准库 std::gcd，负数也按绝对值算。用法：gcd(a, b)
// scope: local
// ==== snippet ====
gcd(${1:a}, ${2:b})$0
// ==== test ====
void solve() {
   int a = 12, b = -18;
   int g =
   SNIPPET
   ;
   assert(g == 6);
   assert(gcd(0, 5) == 5 && gcd(7, 0) == 7);

   return;
}
