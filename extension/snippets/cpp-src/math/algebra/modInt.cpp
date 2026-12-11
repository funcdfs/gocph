// prefix: modInt
// description: 自动取模的整数 Mint（tourist 的 Modular）：+ - * / 直接写，除法自动求逆元，能 cin/cout。改 md 换模数。用法：Mint x = 5; x = x * 3 / 2; power(x, k); x()
// scope: global
// ==== snippet ====
template <typename T>
T inverse(T a, T m) {   // a 模 m 的逆元，要求 gcd(a, m) = 1
   T u = 0, v = 1;
   while (a != 0) {
      T t = m / a;
      m -= t * a;
      swap(a, m);
      u -= t * v;
      swap(u, v);
   }
   assert(m == 1);
   return u;
}

template <typename T>
class Modular {
public:
   using Type = typename decay<decltype(T::value)>::type;

   constexpr Modular() : value() {}
   template <typename U>
   Modular(const U &x) { value = normalize(x); }

   template <typename U>
   static Type normalize(const U &x) {
      Type v = 0;
      if (-mod() <= x && x < mod()) {
         v = static_cast<Type>(x);
      } else {
         v = static_cast<Type>(x % mod());
      }
      if (v < 0) {
         v += mod();
      }
      return v;
   }

   const Type &operator()() const { return value; }   // x() 取出数值
   template <typename U>
   explicit operator U() const { return static_cast<U>(value); }
   constexpr static Type mod() { return T::value; }

   Modular &operator+=(const Modular &other) {
      if ((value += other.value) >= mod()) {
         value -= mod();
      }
      return *this;
   }
   Modular &operator-=(const Modular &other) {
      if ((value -= other.value) < 0) {
         value += mod();
      }
      return *this;
   }
   template <typename U> Modular &operator+=(const U &other) { return *this += Modular(other); }
   template <typename U> Modular &operator-=(const U &other) { return *this -= Modular(other); }
   Modular &operator++() { return *this += 1; }
   Modular &operator--() { return *this -= 1; }
   Modular operator++(int) {
      Modular result(*this);
      *this += 1;
      return result;
   }
   Modular operator--(int) {
      Modular result(*this);
      *this -= 1;
      return result;
   }
   Modular operator-() const { return Modular(-value); }

   template <typename U = T>
   typename enable_if<is_same<typename Modular<U>::Type, int>::value, Modular>::type &operator*=(const Modular &rhs) {
      value = normalize(static_cast<int64>(value) * static_cast<int64>(rhs.value));
      return *this;
   }
   template <typename U = T>
   typename enable_if<is_same<typename Modular<U>::Type, int64>::value, Modular>::type &operator*=(const Modular &rhs) {
      int64 q = int64(static_cast<long double>(value) * static_cast<long double>(rhs.value) / static_cast<long double>(mod()));
      value = normalize(int64(uint64(value) * uint64(rhs.value) - uint64(q) * uint64(mod())));
      return *this;
   }
   template <typename U = T>
   typename enable_if<!is_integral<typename Modular<U>::Type>::value, Modular>::type &operator*=(const Modular &rhs) {
      value = normalize(value * rhs.value);
      return *this;
   }
   Modular &operator/=(const Modular &other) { return *this *= Modular(inverse(other.value, mod())); }

   friend const Type &abs(const Modular &x) { return x.value; }
   template <typename U>
   friend bool operator==(const Modular<U> &lhs, const Modular<U> &rhs);
   template <typename U>
   friend bool operator<(const Modular<U> &lhs, const Modular<U> &rhs);
   template <typename V, typename U>
   friend V &operator>>(V &stream, Modular<U> &number);

private:
   Type value;
};

template <typename T> bool operator==(const Modular<T> &lhs, const Modular<T> &rhs) { return lhs.value == rhs.value; }
template <typename T, typename U> bool operator==(const Modular<T> &lhs, U rhs) { return lhs == Modular<T>(rhs); }
template <typename T, typename U> bool operator==(U lhs, const Modular<T> &rhs) { return Modular<T>(lhs) == rhs; }
template <typename T> bool operator!=(const Modular<T> &lhs, const Modular<T> &rhs) { return !(lhs == rhs); }
template <typename T, typename U> bool operator!=(const Modular<T> &lhs, U rhs) { return !(lhs == rhs); }
template <typename T, typename U> bool operator!=(U lhs, const Modular<T> &rhs) { return !(lhs == rhs); }
template <typename T> bool operator<(const Modular<T> &lhs, const Modular<T> &rhs) { return lhs.value < rhs.value; }

template <typename T> Modular<T> operator+(const Modular<T> &lhs, const Modular<T> &rhs) { return Modular<T>(lhs) += rhs; }
template <typename T, typename U> Modular<T> operator+(const Modular<T> &lhs, U rhs) { return Modular<T>(lhs) += rhs; }
template <typename T, typename U> Modular<T> operator+(U lhs, const Modular<T> &rhs) { return Modular<T>(lhs) += rhs; }
template <typename T> Modular<T> operator-(const Modular<T> &lhs, const Modular<T> &rhs) { return Modular<T>(lhs) -= rhs; }
template <typename T, typename U> Modular<T> operator-(const Modular<T> &lhs, U rhs) { return Modular<T>(lhs) -= rhs; }
template <typename T, typename U> Modular<T> operator-(U lhs, const Modular<T> &rhs) { return Modular<T>(lhs) -= rhs; }
template <typename T> Modular<T> operator*(const Modular<T> &lhs, const Modular<T> &rhs) { return Modular<T>(lhs) *= rhs; }
template <typename T, typename U> Modular<T> operator*(const Modular<T> &lhs, U rhs) { return Modular<T>(lhs) *= rhs; }
template <typename T, typename U> Modular<T> operator*(U lhs, const Modular<T> &rhs) { return Modular<T>(lhs) *= rhs; }
template <typename T> Modular<T> operator/(const Modular<T> &lhs, const Modular<T> &rhs) { return Modular<T>(lhs) /= rhs; }
template <typename T, typename U> Modular<T> operator/(const Modular<T> &lhs, U rhs) { return Modular<T>(lhs) /= rhs; }
template <typename T, typename U> Modular<T> operator/(U lhs, const Modular<T> &rhs) { return Modular<T>(lhs) /= rhs; }

template <typename T, typename U>
Modular<T> power(const Modular<T> &a, const U &b) {   // a 的 b 次方
   assert(b >= 0);
   Modular<T> x = a, res = 1;
   U p = b;
   while (p > 0) {
      if (p & 1) {
         res *= x;
      }
      x *= x;
      p >>= 1;
   }
   return res;
}
template <typename T> bool IsZero(const Modular<T> &number) { return number() == 0; }
template <typename T> string to_string(const Modular<T> &number) { return to_string(number()); }

template <typename U, typename T>
decltype(auto) operator<<(U &stream, const Modular<T> &number) { return stream << number(); }   // cout << x
template <typename U, typename T>
U &operator>>(U &stream, Modular<T> &number) {
   typename common_type<typename Modular<T>::Type, int64>::type x = 0;
   stream >> x;
   number.value = Modular<T>::normalize(x);
   return stream;
}

// 模数运行时才知道时，把下面两行换成：
// using ModType = int;
// struct VarMod { static ModType value; };
// ModType VarMod::value;
// ModType &md = VarMod::value;
// using Mint = Modular<VarMod>;
constexpr int md = ${1:998244353};   // 1000000007  998244353
using Mint = Modular<std::integral_constant<decay<decltype(md)>::type, md>>;
$0
// ==== test ====
void solve() {
   int64 p = md;
   for (int64 a = -20; a <= 20; a++) {
      for (int64 b = -20; b <= 20; b++) {
         Mint x = a, y = b;
         int64 ra = (a % p + p) % p, rb = (b % p + p) % p;
         assert((x + y)() == (ra + rb) % p);
         assert((x - y)() == (ra - rb + p) % p);
         assert((x * y)() == ra * rb % p);
         if (rb != 0) {
            assert(x / y * y == x);
         }
      }
   }
   Mint z = 2;
   assert(power(z, p - 1) == 1);
   assert(Mint(p - 1) + 1 == 0 && -Mint(1) == p - 1);
   Mint w = 7;
   w += 3;
   w *= 4;
   w -= 1;
   w /= 3;
   assert(w == 13 && to_string(w) == "13");
   ostringstream out;
   out << Mint(-1);
   assert(out.str() == to_string(p - 1));

   using Mint64 = Modular<std::integral_constant<int64, 1000000000000000003LL>>;   // int64 模数也行
   Mint64 big = 1000000000000000002LL;
   assert(big * big == 1 && power(Mint64(3), 1000000000000000002LL) == 1);

   return;
}
