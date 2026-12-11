// prefix: all
// description: 写出 a.begin(), a.end()，传给 sort、reverse 这类要一头一尾的函数。
// scope: local
// ==== snippet ====
${1:a}.begin(), ${1:a}.end()$0
// ==== test ====
void solve() {
   vector<int> a = {3, 1, 2};
   sort(
      SNIPPET
   );
   assert((a == vector<int>{1, 2, 3}));

   return;
}
