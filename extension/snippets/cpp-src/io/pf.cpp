// prefix: pf
// description: 格式化输出并换行（std::format 写法），要指定小数位数时用它。用法：println("{:.6f}", ans); 改 6 就是改位数
// scope: local
// ==== snippet ====
println("{:.${1:6}f}", ${2:ans});$0
// ==== test ====
void solve() {
   float64 ans = 3.14159265;
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "3.141593\n");

   return;
}
