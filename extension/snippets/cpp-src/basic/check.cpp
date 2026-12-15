// prefix: check
// description: 写好一个判断条件，它自动帮你输出 YES 或者 NO。在 check 里写不满足时 return false。
// scope: local
// ==== snippet ====
auto check = [&]() -> bool {
   $0
   return true;
};
cout << (check() ? "YES" : "NO") << endl;
// ==== test ====
void solve() {
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "YES\n");

   return;
}
