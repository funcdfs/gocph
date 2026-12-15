// prefix: minElem
// description: 数组里最小的那个值（数组不能是空的）。用法：int mn = ranges::min(a);
// scope: local
// ==== snippet ====
ranges::min(${1:a})$0
// ==== test ====
void solve() {
   vector<int> a = {3, 1, 2};
   int mn =
      SNIPPET
   ;
   assert(mn == 1);

   return;
}
