// prefix: printCase
// description: 输出 "Case #x: "（不换行），有些比赛（如 Kick Start）要求给每组答案编号，后面接着输出答案。
// scope: local
// ==== snippet ====
print("Case #{}: ", ${1:_case});$0
// ==== test ====
void solve() {
   int _case = 3;
   ostringstream oss;
   auto *old = cout.rdbuf(oss.rdbuf());
   SNIPPET
   cout.rdbuf(old);
   assert(oss.str() == "Case #3: ");

   return;
}
