// prefix: pln
// description: 输出并换行（std::format 写法）。用法：println("{}", ans);
// scope: local
// ==== snippet ====
println("{}", ${1:ans});$0
// ==== test ====
void solve() {
   int ans = 42;
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "42\n");

   return;
}
