// prefix: print
// description: 输出但不换行、不加空格，紧挨着往外写。
// scope: local
// ==== snippet ====
cout << ${1:ans};$0
// ==== test ====
void solve() {
   int ans = 7;
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "7");

   return;
}
