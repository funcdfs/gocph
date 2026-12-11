// prefix: lazySegTree
// description: 懒标记线段树：支持「把一段区间整体加一个数」和「查询区间和 / 最小值 / 最大值」。用法：LazySegTree seg(n) 或 seg(a); seg.add(l, r, v) 给 [l, r) 加 v; seg.query(l, r) 返回 Node，.sum / .mn / .mx（下标从 0 开始）
// scope: global
// ==== snippet ====
// 换操作：改 Node 里存的东西、pull（两个儿子合并成父亲）和 apply（整段打上标记）
struct LazySegTree {
   struct Node {
      int64 sum = 0, mn = LLONG_MAX, mx = LLONG_MIN;
      int64 tag = 0;   // 还没下传给儿子的「整段加」
   };
   int n = 0;
   vector<Node> t;

   LazySegTree(int n_ = 0) { init(vector<int64>(n_, 0)); }   // LazySegTree seg(n);
   LazySegTree(const vector<int64> &a) { init(a); }         // LazySegTree seg(a);
   void init(const vector<int64> &a) {
      n = int(a.size());
      t.assign(4 * max(n, 1), Node{});
      auto build = [&](this auto &&self, int p, int l, int r) -> void {
         if (r - l == 1) {
            t[p].sum = t[p].mn = t[p].mx = a[l];
            return;
         }
         int m = (l + r) / 2;
         self(2 * p, l, m);
         self(2 * p + 1, m, r);
         pull(p);
      };
      if (n > 0) {
         build(1, 0, n);
      }
   }
   static Node merge(const Node &a, const Node &b) {
      return {a.sum + b.sum, min(a.mn, b.mn), max(a.mx, b.mx), 0};
   }
   void pull(int p) { t[p] = merge(t[2 * p], t[2 * p + 1]); }
   void apply(int p, int len, int64 v) {   // 节点 p 管 len 个数，整段加 v
      t[p].sum += v * len;
      t[p].mn += v;
      t[p].mx += v;
      t[p].tag += v;
   }
   void push(int p, int l, int r) {
      if (t[p].tag != 0) {
         int m = (l + r) / 2;
         apply(2 * p, m - l, t[p].tag);
         apply(2 * p + 1, r - m, t[p].tag);
         t[p].tag = 0;
      }
   }
   void add(int ql, int qr, int64 v, int p, int l, int r) {
      if (qr <= l || r <= ql) {
         return;
      }
      if (ql <= l && r <= qr) {
         apply(p, r - l, v);
         return;
      }
      push(p, l, r);
      int m = (l + r) / 2;
      add(ql, qr, v, 2 * p, l, m);
      add(ql, qr, v, 2 * p + 1, m, r);
      pull(p);
   }
   void add(int l, int r, int64 v) { add(l, r, v, 1, 0, n); }   // [l, r) 每个数加 v
   Node query(int ql, int qr, int p, int l, int r) {
      if (qr <= l || r <= ql) {
         return Node{};
      }
      if (ql <= l && r <= qr) {
         return t[p];
      }
      push(p, l, r);
      int m = (l + r) / 2;
      return merge(query(ql, qr, 2 * p, l, m), query(ql, qr, 2 * p + 1, m, r));
   }
   Node query(int l, int r) { return query(l, r, 1, 0, n); }   // [l, r)
};
$0
// ==== test ====
void solve() {
   int n = 13;
   vector<int64> b(n, 0);
   for (int i = 0; i < n; i++) {
      b[i] = i * 5 % 11 - 5;
   }
   LazySegTree seg(b);
   for (int t = 0; t < 80; t++) {
      int l = t * 7 % n, r = (t * 3 + 4) % (n + 1);
      if (l > r) {
         swap(l, r);
      }
      int64 v = t % 9 - 4;
      seg.add(l, r, v);
      for (int i = l; i < r; i++) {
         b[i] += v;
      }
      int ql = t * 11 % n, qr = (t * 5 + 1) % (n + 1);
      if (ql > qr) {
         swap(ql, qr);
      }
      if (ql == qr) {
         continue;
      }
      auto res = seg.query(ql, qr);
      assert(res.sum == accumulate(b.begin() + ql, b.begin() + qr, int64(0)));
      assert(res.mn == *min_element(b.begin() + ql, b.begin() + qr));
      assert(res.mx == *max_element(b.begin() + ql, b.begin() + qr));
   }

   return;
}
