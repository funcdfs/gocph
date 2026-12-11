// prefix: frac
// description: 分数类型：自动约分，分母永远是正数，支持 + - * / 和 == < 比较，可以放进 set/map 或排序。用法：Frac x(1, 3), y(1, 6); Frac z = x + y; z.num; z.den
// scope: global
// ==== snippet ====
struct Frac {
   int64 num = 0, den = 1;   // 分子、分母

   Frac() {}
   Frac(int64 a, int64 b = 1) : num(a), den(b) {   // Frac(3) 就是整数 3
      if (den < 0) {
         num = -num;
         den = -den;
      }
      int64 g = gcd(num, den);
      if (g != 0) {
         num /= g;
         den /= g;
      }
   }
   friend Frac operator+(const Frac &x, const Frac &y) { return Frac(x.num * y.den + y.num * x.den, x.den * y.den); }
   friend Frac operator-(const Frac &x, const Frac &y) { return Frac(x.num * y.den - y.num * x.den, x.den * y.den); }
   friend Frac operator*(const Frac &x, const Frac &y) { return Frac(x.num * y.num, x.den * y.den); }
   friend Frac operator/(const Frac &x, const Frac &y) { return Frac(x.num * y.den, x.den * y.num); }
   friend bool operator==(const Frac &x, const Frac &y) { return x.num == y.num && x.den == y.den; }
   friend bool operator<(const Frac &x, const Frac &y) { return x.num * y.den < y.num * x.den; }
   friend ostream &operator<<(ostream &out, const Frac &x) { return out << x.num << '/' << x.den; }
};
$0
// ==== test ====
void solve() {
   Frac x(1, 3), y(1, 6);
   assert((x + y == Frac(1, 2)));
   assert((x - y == Frac(1, 6)));
   assert((x * y == Frac(1, 18)));
   assert((x / y == Frac(2)));
   assert((Frac(2, -4) == Frac(-1, 2)) && Frac(2, -4).den == 2);
   assert(Frac(0, -5).num == 0 && Frac(0, -5).den == 1);
   assert(y < x && !(x < y) && Frac(-1, 2) < Frac(1, 3));
   for (int a = -6; a <= 6; a++) {
      for (int b = 1; b <= 6; b++) {
         for (int c = -6; c <= 6; c++) {
            for (int d = 1; d <= 6; d++) {
               Frac f(a, b), g(c, d);
               assert((f < g) == (a * d < c * b));
               assert((f == g) == (a * d == c * b));
               assert((f + g == Frac(a * d + c * b, b * d)));
            }
         }
      }
   }
   ostringstream out;
   out << Frac(6, -4);
   assert(out.str() == "-3/2");

   return;
}
