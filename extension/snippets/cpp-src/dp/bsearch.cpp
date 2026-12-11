// prefix: bsearch
// description: 二分答案：条件一旦满足、往后就一直满足时，找出第一个满足的整数。把条件写进 ok 里，跑完 lo 就是答案（lo > hi 说明都不满足）
// scope: local
// ==== snippet ====
auto ok = [&](int64 x) -> bool {
   return ${3:check(x)};
};
int64 lo = ${1:1}, hi = ${2:n};   // 答案在 [lo, hi] 里
while (lo <= hi) {
   int64 mid = lo + (hi - lo) / 2;
   if (ok(mid)) {
      hi = mid - 1;
   } else {
      lo = mid + 1;
   }
}
// lo 是第一个满足 ok 的 x
$0
// ==== test ====
void solve() {
   int64 n = 100;
   auto check = [](int64 x) -> bool { return x * x >= 50; };
   SNIPPET
   assert(lo == 8);

   return;
}
