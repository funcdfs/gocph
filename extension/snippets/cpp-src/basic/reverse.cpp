// prefix: reverse
// description: 把数组（或字符串）整个反过来。
// scope: local
// ==== snippet ====
reverse(${1:a}.begin(), ${1:a}.end());$0
// ==== test ====
void solve() {
   vector<int> a = {1, 2, 3};
   SNIPPET
   assert((a == vector<int>{3, 2, 1}));

   return;
}
