// prefix: ask
// description: 交互题专用：ask('?', 1, 2) 把这几个值用空格隔开输出一行，立刻刷新（不等程序结束），再读回评测机回答的一个整数。
// scope: global
// ==== snippet ====
template <class... Args> int64 ask(const Args &...args) {
   int k = 0;
   ((cout << (k++ > 0 ? " " : "") << args), ...);
   cout << '\n' << flush;   // 交互题必须立刻发出去，评测机才会回应（模板把 endl 换成了 '\n'，不会刷新）
   int64 res = 0;
   cin >> res;
   return res;
}
$0
// ==== test ====
void solve() {
   istringstream iss("5 -1");
   ostringstream oss;
   auto *oldIn = cin.rdbuf(iss.rdbuf());
   auto *oldOut = cout.rdbuf(oss.rdbuf());
   int64 a = ask('?', 1, 2);
   int64 b = ask("!", 3);
   cin.rdbuf(oldIn);
   cout.rdbuf(oldOut);
   assert(a == 5 && b == -1);
   assert(oss.str() == "? 1 2\n! 3\n");

   return;
}
