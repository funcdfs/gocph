// prefix: fori
// description: 一个最普通的循环：i 从 0 数到 n-1。
// scope: local
// ==== snippet ====
for (int i = ${1:0}; i < ${2:n}; i++) {
   $0
}
// ==== test ====
void solve() {
   int n = 3;
   SNIPPET
   assert(n == 3);

   return;
}
