// prefix: fork
// description: 普通循环，循环变量叫 k：k 从 0 数到 n-1，三重循环（比如 Floyd）时用。
// scope: local
// ==== snippet ====
for (int k = ${1:0}; k < ${2:n}; k++) {
   $0
}
// ==== test ====
void solve() {
   int n = 3;
   SNIPPET
   assert(n == 3);

   return;
}
