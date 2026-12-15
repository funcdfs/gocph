// prefix: in3
// description: 一次声明并读三个 int，默认叫 x、y、z，比如一条带权边 u v w。
// scope: local
// ==== snippet ====
int ${1:x} = 0, ${2:y} = 0, ${3:z} = 0;
cin >> ${1:x} >> ${2:y} >> ${3:z};$0
// ==== test ====
void solve() {
   istringstream iss("1 2 3");
   auto *old = cin.rdbuf(iss.rdbuf());
   SNIPPET
   cin.rdbuf(old);
   assert(x == 1 && y == 2 && z == 3);

   return;
}
