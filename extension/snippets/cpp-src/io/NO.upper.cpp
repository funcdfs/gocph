// prefix: NO
// description: 输出全大写的 NO 并换行。大小写很较真，别写错（首字母大写版是 no）。
// scope: local
// ==== snippet ====
cout << "NO" << endl;
// ==== test ====
void solve() {
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "NO\n");

   return;
}
