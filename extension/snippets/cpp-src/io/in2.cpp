// prefix: in2
// description: 一次声明并读两个 int，默认叫 x、y，比如一条边、一个坐标。
// scope: local
// ==== snippet ====
int ${1:x} = 0, ${2:y} = 0;
cin >> ${1:x} >> ${2:y};$0
// ==== test ====
void solve() {
   istringstream iss("3 -4");
   auto *old = cin.rdbuf(iss.rdbuf());
   SNIPPET
   cin.rdbuf(old);
   assert(x == 3 && y == -4);

   return;
}
