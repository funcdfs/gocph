// prefix: ternary
// description: 三分查找：整数函数先降后升时找最低点（先升后降找最高点就按注释改两处）。把函数写进 f 里，跑完 best 是最低点的位置
// scope: local
// ==== snippet ====
auto f = [&](int64 x) -> int64 {
   return ${3:calc(x)};
};
int64 lo = ${1:0}, hi = ${2:n};   // 在 [lo, hi] 里找
while (hi - lo > 2) {
   int64 m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
   if (f(m1) > f(m2)) {   // 求最高点改成 <
      lo = m1;
   } else {
      hi = m2;
   }
}
int64 best = lo;   // 剩下至多 3 个点，逐个比较
for (int64 x = lo + 1; x <= hi; x++) {
   if (f(x) < f(best)) {   // 求最高点改成 >
      best = x;
   }
}
$0
// ==== test ====
void solve() {
   int64 n = 1000;
   auto calc = [](int64 x) -> int64 { return (x - 373) * (x - 373) + 5; };
   SNIPPET
   assert(best == 373 && f(best) == 5);

   return;
}
