// prefix: bsearchF
// description: 实数版二分答案：答案是小数时用它，固定二分 100 次。把条件写进 ok 里（满足以后一直满足），跑完 lo 和 hi 都逼近第一个满足的位置
// scope: local
// ==== snippet ====
auto ok = [&](float64 x) -> bool {
   return ${3:check(x)};
};
float64 lo = ${1:0.0}, hi = ${2:1e9};
for (int it = 0; it < 100; it++) {
   float64 mid = (lo + hi) / 2;
   if (ok(mid)) {
      hi = mid;
   } else {
      lo = mid;
   }
}
// hi 是第一个满足 ok 的 x（精度内）
$0
// ==== test ====
void solve() {
   auto check = [](float64 x) -> bool { return x * x >= 2; };
   SNIPPET
   assert(fabs(hi - sqrt(2.0)) < 1e-9);

   return;
}
