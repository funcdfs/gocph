// prefix: maxElem
// description: 数组里最大的那个值（数组不能是空的）。用法：int mx = ranges::max(a);
// scope: local
// ==== snippet ====
ranges::max(${1:a})$0
// ==== test ====
void solve() {
   vector<int> a = {3, 1, 2};
   int mx =
      SNIPPET
   ;
   assert(mx == 3);

   return;
}
