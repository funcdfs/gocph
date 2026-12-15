// prefix: in
// description: 声明一个 int 并读进来。用法：in 回车得到 int n = 0; cin >> n;
// scope: local
// ==== snippet ====
int ${1:n} = 0;
cin >> ${1:n};$0
// ==== test ====
void solve() {
   istringstream iss("42");
   auto *old = cin.rdbuf(iss.rdbuf());
   SNIPPET
   cin.rdbuf(old);
   assert(n == 42);

   return;
}
