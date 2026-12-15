// prefix: closestPair
// description: 平面最近点对（分治，O(n log n)）：返回所有点对里最近距离的平方（避免开方误差），真正距离是它的平方根；少于 2 个点返回类型最大值。需要先有 geom（或任何带 x、y 的点类型）。用法：auto d2 = closestPair(ps);
// scope: global
// ==== snippet ====
// 最近点对：返回距离的平方
template <class Pt>
auto closestPair(vector<Pt> p) {
   using T = decltype(Pt::x);
   sort(p.begin(), p.end(), [](const Pt &a, const Pt &b) { return a.x < b.x; });
   auto byY = [](const Pt &a, const Pt &b) { return a.y < b.y; };
   auto rec = [&](this auto &&self, int l, int r) -> T {   // 处理 [l, r)，结束时这一段按 y 排好
      if (r - l <= 1) {
         return numeric_limits<T>::max();
      }
      int m = (l + r) / 2;
      T midx = p[m].x;
      T d = min(self(l, m), self(m, r));
      inplace_merge(p.begin() + l, p.begin() + m, p.begin() + r, byY);
      vector<Pt> strip;   // 离中线足够近的点才可能跨两边配对
      for (int i = l; i < r; i++) {
         T dx = p[i].x - midx;
         if (dx * dx < d) {
            strip.push_back(p[i]);
         }
      }
      for (int i = 0; i < int(strip.size()); i++) {
         for (int j = i + 1; j < int(strip.size()); j++) {
            T dy = strip[j].y - strip[i].y;
            if (dy * dy >= d) {
               break;
            }
            T dx = strip[j].x - strip[i].x;
            d = min(d, dx * dx + dy * dy);
         }
      }
      return d;
   };
   return rec(0, int(p.size()));
}
$0
// ==== test ====
template <class T>
struct Point {
   T x = 0, y = 0;
   Point operator-(const Point &o) const { return {x - o.x, y - o.y}; }
   bool operator==(const Point &o) const { return tie(x, y) == tie(o.x, o.y); }
};
template <class T> T cross(const Point<T> &a, const Point<T> &b) { return a.x * b.y - a.y * b.x; }
using P = Point<int64>;

void solve() {
   mt19937 rng(7);
   for (int it = 0; it < 100; it++) {
      int n = int(rng() % 30) + 2;
      vector<P> ps(n);
      for (auto &x : ps) {
         x = {int64(rng() % 100) - 50, int64(rng() % 100) - 50};
      }
      int64 best = LLONG_MAX;
      for (int i = 0; i < n; i++) {
         for (int j = i + 1; j < n; j++) {
            P d = ps[i] - ps[j];
            best = min(best, d.x * d.x + d.y * d.y);
         }
      }
      assert(closestPair(ps) == best);
   }
   assert(closestPair(vector<P>{{0, 0}, {3, 4}}) == 25);

   return;
}
