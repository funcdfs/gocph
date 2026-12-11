// prefix: fenwickRange
// description: 树状数组加强版：支持「把一段区间整体加一个数」和「查询一段区间的和」。用法：FenwickRange f(n); f.rangeAdd(l, r, v) 给 [l, r) 加 v; f.rangeSum(l, r) 是 [l, r) 的和（下标从 0 开始）
// scope: global
// ==== snippet ====
struct FenwickRange {
   int n = 0;
   vector<int64> d1, d2;   // 差分 d[i] 和 d[i] * i 的树状数组

   FenwickRange(int n_ = 0) { init(n_); }   // FenwickRange f(n);
   void init(int n_) {
      n = n_;
      d1.assign(n + 1, 0);
      d2.assign(n + 1, 0);
   }
   void update(int p, int64 v) {   // 差分数组 d[p] += v，p 从 1 开始
      for (int i = p; i <= n; i += i & -i) {
         d1[i] += v;
         d2[i] += v * p;
      }

      return;
   }
   void rangeAdd(int l, int r, int64 v) {   // [l, r) 每个数加 v
      update(l + 1, v);
      update(r + 1, -v);

      return;
   }
   int64 prefix(int x) {   // [0, x) 的和
      int64 s = 0;
      for (int i = x; i > 0; i -= i & -i) {
         s += (x + 1) * d1[i] - d2[i];
      }
      return s;
   }
   int64 rangeSum(int l, int r) { return prefix(r) - prefix(l); }   // [l, r) 的和
};
$0
// ==== test ====
void solve() {
   int n = 12;
   FenwickRange f(n);
   vector<int64> b(n, 0);
   for (int t = 0; t < 60; t++) {
      int l = (t * 7) % n, r = (t * 5 + 3) % (n + 1);
      if (l > r) {
         swap(l, r);
      }
      int64 v = t % 7 - 3;
      f.rangeAdd(l, r, v);
      for (int i = l; i < r; i++) {
         b[i] += v;
      }
      int ql = (t * 11) % n, qr = (t * 13) % (n + 1);
      if (ql > qr) {
         swap(ql, qr);
      }
      assert(f.rangeSum(ql, qr) == accumulate(b.begin() + ql, b.begin() + qr, int64(0)));
   }

   return;
}
