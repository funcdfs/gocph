// prefix: discrete
// description: 离散化：把很大很稀疏的数值压缩成 0、1、2……的小下标。rk[i] 是 a[i] 排第几（从 0 开始），vals[rk[i]] 能还原原值。
// scope: local
// ==== snippet ====
auto ${1:vals} = ${2:a};
sort(${1:vals}.begin(), ${1:vals}.end());
${1:vals}.erase(unique(${1:vals}.begin(), ${1:vals}.end()), ${1:vals}.end());
vector<int> ${3:rk}(${2:a}.size(), 0);   // rk[i]：a[i] 是第几小（去重后，从 0 开始）
for (int i = 0; i < int(${2:a}.size()); i++) {
   ${3:rk}[i] = int(lower_bound(${1:vals}.begin(), ${1:vals}.end(), ${2:a}[i]) - ${1:vals}.begin());
}
$0
// ==== test ====
void solve() {
   vector<int64> a = {1000000000000LL, 5, 1000000000000LL, -7};
   SNIPPET
   assert((rk == vector<int>{2, 1, 2, 0}));
   assert(vals[rk[0]] == 1000000000000LL && int(vals.size()) == 3);

   return;
}
