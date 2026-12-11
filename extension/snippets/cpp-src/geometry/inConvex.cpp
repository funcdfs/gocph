// prefix: inConvex
// description: 判断点在不在凸多边形里（二分，O(log n)）：hull 是按逆时针排列、至少 3 个顶点的凸多边形（convexHull 的结果可以直接用），点在边上也算在里面。用法：inConvex(hull, p)
// scope: global
// ==== snippet ====
// 点在凸多边形内（含边界）：以 hull[0] 为原点，二分找 p 落在哪个扇形里
template <class Pt>
bool inConvex(const vector<Pt> &hull, const Pt &p) {
   auto turn = [](const Pt &o, const Pt &a, const Pt &b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); };
   int n = int(hull.size());
   const Pt &o = hull[0];
   if (turn(o, hull[1], p) < 0 || turn(o, hull[n - 1], p) > 0) {
      return false;
   }
   int lo = 1, hi = n - 1;
   while (lo + 1 < hi) {
      int mid = (lo + hi) / 2;
      if (turn(o, hull[mid], p) >= 0) {
         lo = mid;
      } else {
         hi = mid;
      }
   }
   return turn(hull[lo], hull[lo + 1], p) >= 0;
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
   vector<P> hull = {{0, 0}, {4, 0}, {6, 3}, {3, 6}, {0, 4}};   // 逆时针
   int n = int(hull.size());
   for (int x = -2; x <= 8; x++) {
      for (int y = -2; y <= 8; y++) {
         P p{x, y};
         bool want = true;   // 暴力：在每条边的左侧或线上
         for (int i = 0; i < n; i++) {
            want = want && cross(hull[(i + 1) % n] - hull[i], p - hull[i]) >= 0;
         }
         assert(inConvex(hull, p) == want);
      }
   }
   assert(inConvex(hull, P{2, 0}) && inConvex(hull, P{0, 0}) && !inConvex(hull, P{5, 6}));

   return;
}
