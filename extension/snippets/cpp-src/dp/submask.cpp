// prefix: submask
// description: 枚举子集：把 mask 的所有非空子集从大到小走一遍，对所有 mask 一起枚举总共 O(3^n)。sub 就是当前子集
// scope: local
// ==== snippet ====
for (int sub = ${1:mask}; sub > 0; sub = (sub - 1) & ${1:mask}) {
   ${2:use(sub)};$0
}
// ==== test ====
void solve() {
   int mask = 0b1011;
   vector<int> subs;
   auto use = [&](int s) { subs.push_back(s); };
   SNIPPET
   assert((subs == vector<int>{11, 10, 9, 8, 3, 2, 1}));

   return;
}
