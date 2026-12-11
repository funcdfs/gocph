// prefix: sortIdx
// description: 按 a 的值排出下标顺序，原数组一动不动。适合「按 a 排序，同时让 b 跟着一起动」：遍历 idx，用 a[idx[k]]、b[idx[k]]
// scope: local
// ==== snippet ====
vector<int> ${1:idx}(${2:a}.size(), 0);
iota(${1:idx}.begin(), ${1:idx}.end(), 0);
stable_sort(${1:idx}.begin(), ${1:idx}.end(), [&](int i, int j) -> bool { return ${2:a}[i] < ${2:a}[j]; });$0
// ==== test ====
void solve() {
   vector<int> a = {30, 10, 20, 10};
   SNIPPET
   assert((idx == vector<int>{1, 3, 2, 0}));
   assert((a == vector<int>{30, 10, 20, 10}));

   return;
}
