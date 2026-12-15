// prefix: odt
// description: 珂朵莉树：把数组切成若干段「值相同」的连续段，擅长「把一段区间整个变成某个值」（数据随机时很快）。用法：ODT o(a); o.assign(l, r, v) 把 [l, r) 改成 v; o.get(x); 遍历 o.split(l) 到 o.split(r) 之间的段做区间加、求和等
// scope: global
// ==== snippet ====
struct ODT {
   int n = 0;
   map<int, int64> seg;   // seg[l] = v：从 l 开始到下一段开头之前，值都是 v

   ODT(const vector<int64> &a) {   // ODT o(a);
      n = int(a.size());
      for (int i = 0; i < n; i++) {
         if (i == 0 || a[i] != a[i - 1]) {
            seg[i] = a[i];
         }
      }
      seg[n] = 0;   // 哨兵
   }
   map<int, int64>::iterator split(int x) {   // 在 x 处切开，返回从 x 开始的那一段
      auto it = prev(seg.upper_bound(x));
      if (it->first == x) {
         return it;
      }
      return seg.emplace_hint(next(it), x, it->second);
   }
   void assign(int l, int r, int64 v) {   // [l, r) 全变成 v
      auto itr = split(r), itl = split(l);   // 先切 r 再切 l，迭代器才不会失效
      seg.erase(itl, itr);
      seg[l] = v;

      return;
   }
   void add(int l, int r, int64 v) {   // [l, r) 每个数加 v
      auto itr = split(r);
      for (auto it = split(l); it != itr; it++) {
         it->second += v;
      }

      return;
   }
   int64 sum(int l, int r) {   // [l, r) 的和
      auto itr = split(r);
      int64 res = 0;
      for (auto it = split(l); it != itr; it++) {
         res += it->second * (next(it)->first - it->first);
      }
      return res;
   }
   int64 get(int x) { return prev(seg.upper_bound(x))->second; }
};
$0
// ==== test ====
void solve() {
   int n = 12;
   vector<int64> b(n, 0);
   for (int i = 0; i < n; i++) {
      b[i] = i % 3;
   }
   ODT o(b);
   for (int t = 0; t < 80; t++) {
      int l = t * 7 % n, r = (t * 5 + 3) % (n + 1);
      if (l > r) {
         swap(l, r);
      }
      int64 v = t % 6;
      if (t % 2 == 0) {
         o.assign(l, r, v);
         for (int i = l; i < r; i++) {
            b[i] = v;
         }
      } else {
         o.add(l, r, v);
         for (int i = l; i < r; i++) {
            b[i] += v;
         }
      }
      int ql = t * 11 % n, qr = (t * 3 + 1) % (n + 1);
      if (ql > qr) {
         swap(ql, qr);
      }
      assert(o.sum(ql, qr) == accumulate(b.begin() + ql, b.begin() + qr, int64(0)));
      assert(o.get(ql % n) == b[ql % n]);
   }

   return;
}
