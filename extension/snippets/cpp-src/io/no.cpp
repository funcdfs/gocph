// prefix: no
// description: 输出 No 并换行（首字母大写）。大小写很较真，别写错（全大写版是 NO）。
// scope: local
// ==== snippet ====
cout << "No" << endl;
// ==== test ====
void solve() {
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "No\n");

   return;
}
