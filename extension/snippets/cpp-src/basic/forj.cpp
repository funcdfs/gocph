// prefix: forj
// description: 普通循环，循环变量叫 j：j 从 0 数到 m-1，常套在 fori 里面。
// scope: local
// ==== snippet ====
for (int j = ${1:0}; j < ${2:m}; j++) {
   $0
}
// ==== test ====
void solve() {
   int m = 3;
   SNIPPET
   assert(m == 3);

   return;
}
