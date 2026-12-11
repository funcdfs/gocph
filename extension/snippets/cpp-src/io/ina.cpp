// prefix: ina
// description: 声明一个长度为 n 的 int 数组并整行读进来（模板里重载了 cin >> vector）。
// scope: local
// ==== snippet ====
vector<${1:int}> ${2:a}(${3:n}, 0);
cin >> ${2:a};$0
// ==== test ====
void solve() {
   int n = 3;
   istringstream iss("3 1 2");
   auto *old = cin.rdbuf(iss.rdbuf());
   SNIPPET
   cin.rdbuf(old);
   assert((a == vector<int>{3, 1, 2}));

   return;
}
