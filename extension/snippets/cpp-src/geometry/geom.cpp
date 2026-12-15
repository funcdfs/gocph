// prefix: geom
// description: 几何基础：点 / 向量的加减、数乘、点积、叉积、长度。整数坐标用 Point<int64>，浮点用 Point<long double>。用法：using P = Point<int64>; P a{1, 2}, b{3, 4}; cross(a, b); cross(o, a, b) > 0 表示 o->a->b 逆时针
// scope: global
// ==== snippet ====
// 点 / 向量：using P = Point<int64>; 浮点坐标用 Point<long double>
template <class T>
struct Point {
   T x = 0, y = 0;

   Point operator+(const Point &o) const { return {x + o.x, y + o.y}; }
   Point operator-(const Point &o) const { return {x - o.x, y - o.y}; }
   Point operator*(T k) const { return {x * k, y * k}; }
   bool operator<(const Point &o) const { return tie(x, y) < tie(o.x, o.y); }
   bool operator==(const Point &o) const { return tie(x, y) == tie(o.x, o.y); }
};
template <class T> T dot(const Point<T> &a, const Point<T> &b) { return a.x * b.x + a.y * b.y; }
template <class T> T cross(const Point<T> &a, const Point<T> &b) { return a.x * b.y - a.y * b.x; }
// > 0：o->a->b 逆时针（b 在 oa 左边）；= 0：三点共线；< 0：顺时针
template <class T> T cross(const Point<T> &o, const Point<T> &a, const Point<T> &b) { return cross(a - o, b - o); }
template <class T> T norm2(const Point<T> &a) { return dot(a, a); }   // 长度的平方
template <class T> long double len(const Point<T> &a) { return sqrt((long double)norm2(a)); }
$0
// ==== test ====
void solve() {
   using P = Point<int64>;
   P a{1, 2}, b{3, 4}, o{0, 0};
   assert((a + b == P{4, 6}) && (b - a == P{2, 2}) && (a * 3 == P{3, 6}));
   assert(dot(a, b) == 11 && cross(a, b) == -2 && cross(b, a) == 2);
   assert(cross(o, P{1, 0}, P{0, 1}) > 0 && cross(o, P{1, 1}, P{2, 2}) == 0);
   assert(norm2(b) == 25 && fabsl(len(b) - 5) < 1e-12L);
   assert(a < b && !(b < a));
   using D = Point<long double>;
   D c{0.5L, 1.5L};
   assert(fabsl(cross(c, D{1, 1}) - (0.5L - 1.5L)) < 1e-12L);

   return;
}
