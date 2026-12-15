// prefix: yes
// description: 输出 Yes 并换行（首字母大写）。大小写很较真，别写错（全大写版是 YES）。
// scope: local
// ==== snippet ====
cout << "Yes" << endl;
// ==== test ====
void solve() {
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "Yes\n");

   return;
}
