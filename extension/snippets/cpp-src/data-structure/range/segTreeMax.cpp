// prefix: segTreeMax
// description: 线段树单点赋值、区间最大值版：比 segTree 更轻。用法：SegTreeMax seg(n); seg.set(p, v) 把位置 p 改成 v; seg.query(l, r) 是 [l, r) 的最大值（没设置过的位置按 0 算，空区间返回 LLONG_MIN，下标从 0 开始）
// scope: global
// ==== snippet ====
struct SegTreeMax {
   int n = 0;
   vector<int64> t;   // t[n + i] 是叶子 i

   SegTreeMax(int n_ = 0) { init(n_); }   // SegTreeMax seg(n);
   void init(int n_) {
      n = n_;
      t.assign(2 * n, 0);
   }
   void set(int p, int64 v) {   // 想取 max 就 set(p, max(seg.get(p), v))
      p += n;
      t[p] = v;
      for (p /= 2; p >= 1; p /= 2) {
         t[p] = max(t[2 * p], t[2 * p + 1]);
      }

      return;
   }
   int64 get(int p) { return t[p + n]; }
   int64 query(int l, int r) {   // [l, r) 的最大值
      int64 res = LLONG_MIN;
      for (l += n, r += n; l < r; l /= 2, r /= 2) {
         if (l & 1) {
            res = max(res, t[l++]);
         }
         if (r & 1) {
            res = max(res, t[--r]);
         }
      }
      return res;
   }
};
$0
// ==== test ====
void solve() {
   int n = 9;
   SegTreeMax seg(n);
   vector<int64> b(n, 0);
   for (int t = 0; t < 60; t++) {
      int p = t * 4 % n;
      int64 v = (t * 37) % 23 - 11;
      seg.set(p, v);
      b[p] = v;
      int l = t * 7 % n, r = (t * 2 + 1) % (n + 1);
      if (l > r) {
         swap(l, r);
      }
      int64 want = l < r ? *max_element(b.begin() + l, b.begin() + r) : LLONG_MIN;
      assert(seg.query(l, r) == want);
   }

   return;
}
