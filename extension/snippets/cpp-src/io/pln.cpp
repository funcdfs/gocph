// prefix: pln
// description: 输出并换行。可以用 << 串好几个值，也可以直接输出整个 vector（元素之间自动加空格）。
// scope: local
// ==== snippet ====
cout << ${1:ans} << endl;$0
// ==== test ====
void solve() {
   vector<int> ans = {1, 2, 3};
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "1 2 3\n");

   return;
}
