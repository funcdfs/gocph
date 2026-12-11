// prefix: segTree
// description: 线段树（单点修改、区间查询）：维护什么、怎么合并写在 Info 里，默认是区间和。用法：SegTree<Info> seg(n); seg.set(i, {v}); seg.query(l, r).sum 是 [l, r) 的结果; seg.get(i)（下标从 0 开始）
// scope: global
// ==== snippet ====
// 换操作只改 Info：默认构造要是「单位元」（不影响合并结果），operator+ 是合并规则（可以不满足交换律）
// 例：区间最小值 struct Info { int64 mn = LLONG_MAX; }; Info operator+(const Info &a, const Info &b) { return {min(a.mn, b.mn)}; }
struct Info {
   int64 sum = 0;
};
Info operator+(const Info &a, const Info &b) { return {a.sum + b.sum}; }

template <class T>
struct SegTree {
   int n = 0;
   vector<T> t;   // t[n + i] 是叶子 i

   SegTree(int n_ = 0) { init(vector<T>(n_)); }   // SegTree<Info> seg(n);
   SegTree(const vector<T> &a) { init(a); }       // SegTree<Info> seg(a);
   void init(const vector<T> &a) {
      n = int(a.size());
      t.assign(2 * n, T{});
      for (int i = 0; i < n; i++) {
         t[n + i] = a[i];
      }
      for (int i = n - 1; i >= 1; i--) {
         t[i] = t[2 * i] + t[2 * i + 1];
      }
   }
   void set(int p, const T &v) {   // 把位置 p 改成 v；想「加」就 set(p, get(p) + v)
      p += n;
      t[p] = v;
      for (p /= 2; p >= 1; p /= 2) {
         t[p] = t[2 * p] + t[2 * p + 1];
      }

      return;
   }
   T get(int p) { return t[p + n]; }
   T query(int l, int r) {   // [l, r) 按从左到右的顺序合并
      T resl{}, resr{};
      for (l += n, r += n; l < r; l /= 2, r /= 2) {
         if (l & 1) {
            resl = resl + t[l++];
         }
         if (r & 1) {
            resr = t[--r] + resr;
         }
      }
      return resl + resr;
   }
};
$0
// ==== test ====
void solve() {
   int n = 11;
   vector<Info> init(n);
   vector<int64> b(n, 0);
   for (int i = 0; i < n; i++) {
      b[i] = i * 3 % 7;
      init[i] = {b[i]};
   }
   SegTree<Info> seg(init);
   for (int t = 0; t < 60; t++) {
      int p = t * 5 % n;
      int64 v = t % 9 - 4;
      seg.set(p, seg.get(p) + Info{v});
      b[p] += v;
      int l = t * 7 % n, r = (t * 3 + 2) % (n + 1);
      if (l > r) {
         swap(l, r);
      }
      assert(seg.query(l, r).sum == accumulate(b.begin() + l, b.begin() + r, int64(0)));
   }

   return;
}
