// prefix: maxOf
// description: 好几个数里取最大的。用法：max({a, b, c})，类型要一致
// scope: local
// ==== snippet ====
max({${1:a}, ${2:b}, ${3:c}})$0
// ==== test ====
void solve() {
   int a = 3, b = 1, c = 2;
   int mx =
      SNIPPET
   ;
   assert(mx == 3);

   return;
}
