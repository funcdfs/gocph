// prefix: convexHull
// description: 凸包（Andrew）：用最小的凸多边形把所有点围起来，返回顶点，按逆时针排列，共线的中间点不保留。需要先有 geom（或任何带 x、y 的点类型）。用法：auto hull = convexHull(ps);
// scope: global
// ==== snippet ====
// 凸包：返回逆时针顶点，去掉共线点；点数 <= 2 时原样返回（已去重）
template <class Pt>
vector<Pt> convexHull(vector<Pt> p) {
   sort(p.begin(), p.end(), [](const Pt &a, const Pt &b) { return tie(a.x, a.y) < tie(b.x, b.y); });
   p.erase(unique(p.begin(), p.end(), [](const Pt &a, const Pt &b) { return tie(a.x, a.y) == tie(b.x, b.y); }), p.end());
   int n = int(p.size());
   if (n <= 2) {
      return p;
   }
   auto turn = [](const Pt &o, const Pt &a, const Pt &b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); };
   vector<Pt> h(2 * n);
   int k = 0;
   for (int i = 0; i < n; i++) {   // 下凸壳
      while (k >= 2 && turn(h[k - 2], h[k - 1], p[i]) <= 0) {
         k--;
      }
      h[k++] = p[i];
   }
   for (int i = n - 2, t = k + 1; i >= 0; i--) {   // 上凸壳
      while (k >= t && turn(h[k - 2], h[k - 1], p[i]) <= 0) {
         k--;
      }
      h[k++] = p[i];
   }
   h.resize(k - 1);
   return h;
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
   vector<P> ps = {{0, 0}, {2, 0}, {1, 0}, {2, 2}, {0, 2}, {1, 1}, {1, 2}, {0, 1}, {2, 2}};
   auto hull = convexHull(ps);
   assert((hull == vector<P>{{0, 0}, {2, 0}, {2, 2}, {0, 2}}));
   assert((convexHull(vector<P>{{0, 0}, {1, 1}, {2, 2}}) == vector<P>{{0, 0}, {2, 2}}));
   assert((convexHull(vector<P>{{3, 3}, {3, 3}}) == vector<P>{{3, 3}}));
   // 随机点：每条边都让所有点在左侧（或线上）
   mt19937 rng(1);
   for (int it = 0; it < 50; it++) {
      vector<P> q(20);
      for (auto &x : q) {
         x = {int64(rng() % 10), int64(rng() % 10)};
      }
      auto h = convexHull(q);
      int m = int(h.size());
      for (int i = 0; i < m && m >= 3; i++) {
         P a = h[i], b = h[(i + 1) % m], c = h[(i + 2) % m];
         assert(cross(b - a, c - b) > 0);
         for (auto x : q) {
            assert(cross(b - a, x - a) >= 0);
         }
      }
   }

   return;
}
