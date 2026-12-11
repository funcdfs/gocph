// prefix: nextPermutation
// description: 按字典序从小到大枚举数组的全部排列（有重复值也只出现一次）。在循环体里处理当前的 a。
// scope: local
// ==== snippet ====
sort(${1:a}.begin(), ${1:a}.end());
do {
   $0
} while (next_permutation(${1:a}.begin(), ${1:a}.end()));
// ==== test ====
void solve() {
   vector<int> a = {2, 1, 2};
   SNIPPET
   assert((a == vector<int>{1, 2, 2}));
   int cnt = 0;
   do {
      cnt++;
   } while (next_permutation(a.begin(), a.end()));
   assert(cnt == 3);

   return;
}
