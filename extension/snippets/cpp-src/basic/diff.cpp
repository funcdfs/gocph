// prefix: diff
// description: 差分：给区间整体加一个数时只在两头记一笔，最后求一次前缀和算总账。用法：add(l, r, v) 给闭区间 [l, r] 加 v，全部加完后 d[i] 就是位置 i 的值
// scope: local
// ==== snippet ====
vector<int64> ${1:d}(${2:n} + 1, 0);
auto add = [&](int l, int r, int64 v) -> void {   // 闭区间 [l, r] 整体加 v
   ${1:d}[l] += v;
   ${1:d}[r + 1] -= v;

   return;
};
$0
for (int i = 1; i < ${2:n}; i++) {   // 全部加完后求前缀和，d[i] 就是位置 i 的最终值
   ${1:d}[i] += ${1:d}[i - 1];
}
// ==== test ====
void solve() {
   int n = 5;
   SNIPPET
   add(0, 4, 1);   // 片段里 $0 处没有操作，这里检查 add 本身
   add(1, 2, 10);
   for (int i = 1; i < n; i++) {
      d[i] += d[i - 1];
   }
   assert((d == vector<int64>{1, 11, 11, 1, 1, -1}));

   return;
}
