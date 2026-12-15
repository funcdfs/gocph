// prefix: countInversions
// description: 逆序对：数组里「前面的数比后面的大」的数对一共有多少，归并排序 O(n log n)，数值多大都行。用法：int64 cnt = countInversions(a);（a 按值传入，不会被改）
// scope: local
// ==== snippet ====
auto countInversions = [](vector<int64> a) -> int64 {
   int n = int(a.size());
   vector<int64> tmp(n, 0);
   auto rec = [&](this auto &&self, int l, int r) -> int64 {   // 排好 [l, r) 并返回其中的逆序对数
      if (r - l <= 1) {
         return 0;
      }
      int m = (l + r) / 2;
      int64 res = self(l, m) + self(m, r);
      int i = l, j = m, k = l;
      while (i < m || j < r) {
         if (j == r || (i < m && a[i] <= a[j])) {
            tmp[k++] = a[i++];
         } else {
            res += m - i;   // a[i..m) 都比 a[j] 大
            tmp[k++] = a[j++];
         }
      }
      copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
      return res;
   };
   return rec(0, n);
};$0
// ==== test ====
void solve() {
   SNIPPET
   vector<int64> a = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 1000000000000};
   int n = int(a.size());
   int64 want = 0;
   for (int i = 0; i < n; i++) {
      for (int j = i + 1; j < n; j++) {
         want += a[i] > a[j];
      }
   }
   assert(countInversions(a) == want);
   assert(countInversions({}) == 0);
   assert(countInversions({2, 1}) == 1);

   return;
}
