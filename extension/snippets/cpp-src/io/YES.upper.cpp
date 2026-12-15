// prefix: YES
// description: 输出全大写的 YES 并换行。大小写很较真，别写错（首字母大写版是 yes）。
// scope: local
// ==== snippet ====
cout << "YES" << endl;
// ==== test ====
void solve() {
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "YES\n");

   return;
}
