// prefix: upperBound
// description: 在排好序的数组里，找第一个大于 x 的下标；没有比 x 大的时得到 a.size()。
// scope: local
// ==== snippet ====
int ${1:idx} = int(upper_bound(${2:a}.begin(), ${2:a}.end(), ${3:x}) - ${2:a}.begin());$0
// ==== test ====
void solve() {
   vector<int> a = {1, 2, 2, 4};
   int x = 2;
   SNIPPET
   assert(idx == 3);

   return;
}
