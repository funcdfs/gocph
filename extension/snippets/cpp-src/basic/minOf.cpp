// prefix: minOf
// description: 好几个数里取最小的。用法：min({a, b, c})，类型要一致
// scope: local
// ==== snippet ====
min({${1:a}, ${2:b}, ${3:c}})$0
// ==== test ====
void solve() {
   int a = 3, b = 1, c = 2;
   int mn =
      SNIPPET
   ;
   assert(mn == 1);

   return;
}
