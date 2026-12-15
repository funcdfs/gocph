// prefix: iota
// description: 把数组填成 0、1、2、3……（起点可以改）。常用来初始化下标数组。
// scope: local
// ==== snippet ====
iota(${1:a}.begin(), ${1:a}.end(), ${2:0});$0
// ==== test ====
void solve() {
   vector<int> a(4, 0);
   SNIPPET
   assert((a == vector<int>{0, 1, 2, 3}));

   return;
}
