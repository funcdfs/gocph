// prefix: fill
// description: 把数组整个填成同一个值。
// scope: local
// ==== snippet ====
fill(${1:a}.begin(), ${1:a}.end(), ${2:0});$0
// ==== test ====
void solve() {
   vector<int> a = {1, 2, 3};
   SNIPPET
   assert((a == vector<int>{0, 0, 0}));

   return;
}
