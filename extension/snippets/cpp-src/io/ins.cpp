// prefix: ins
// description: 声明一个字符串并读进来，读到下一个空格或换行为止，也就是一个单词。
// scope: local
// ==== snippet ====
string ${1:s};
cin >> ${1:s};$0
// ==== test ====
void solve() {
   istringstream iss("hello world");
   auto *old = cin.rdbuf(iss.rdbuf());
   SNIPPET
   cin.rdbuf(old);
   assert(s == "hello");

   return;
}
