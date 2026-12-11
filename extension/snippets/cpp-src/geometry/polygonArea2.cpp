// prefix: polygonArea2
// description: 多边形面积的两倍（鞋带公式），整数坐标时结果也是整数。顶点按顺时针或逆时针给都行，结果都是正数；边不能相交。用法：auto s2 = polygonArea2(ps);
// scope: global
// ==== snippet ====
// 鞋带公式：返回面积 * 2（取绝对值）
template <class Pt>
auto polygonArea2(const vector<Pt> &p) {
   int n = int(p.size());
   decltype(Pt::x) s = 0;
   for (int i = 0; i < n; i++) {
      const Pt &a = p[i], &b = p[(i + 1) % n];
      s += a.x * b.y - a.y * b.x;
   }
   return s < 0 ? -s : s;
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
   vector<P> sq = {{0, 0}, {2, 0}, {2, 2}, {0, 2}};
   assert(polygonArea2(sq) == 8);
   reverse(sq.begin(), sq.end());
   assert(polygonArea2(sq) == 8);
   vector<P> tri = {{0, 0}, {3, 0}, {0, 1}};
   assert(polygonArea2(tri) == 3);
   vector<P> concave = {{0, 0}, {4, 0}, {4, 4}, {2, 1}, {0, 4}};
   assert(polygonArea2(concave) == 32 - 12);

   return;
}
