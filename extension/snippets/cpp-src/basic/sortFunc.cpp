// prefix: sortFunc
// description: 按你自己定的规则排序。默认 lhs < rhs 是从小到大；想从大到小改成 lhs > rhs，也可以比较 pair 的某一维。
// scope: local
// ==== snippet ====
sort(${1:a}.begin(), ${1:a}.end(), [&](const auto &lhs, const auto &rhs) -> bool {
   return ${2:lhs > rhs};
});$0
// ==== test ====
void solve() {
   vector<int> a = {1, 3, 2};
   SNIPPET
   assert((a == vector<int>{3, 2, 1}));

   return;
}
