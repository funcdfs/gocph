// prefix: sort
// description: 从小到大排序整个数组。想从大到小用 sortFunc。
// scope: local
// ==== snippet ====
sort(${1:a}.begin(), ${1:a}.end());$0
// ==== test ====
void solve() {
   vector<int> a = {3, 1, 2};
   SNIPPET
   assert((a == vector<int>{1, 2, 3}));

   return;
}
