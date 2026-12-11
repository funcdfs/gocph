// prefix: ntt
// description: 多项式乘法（模 998244353，NTT），O(n log n)：两组系数相乘得到新系数，也能做大数乘法、卷积计数。用法：vector<int64> c = convolution(a, b);
// scope: global
// ==== snippet ====
namespace ntt {
   constexpr int64 MOD = 998244353, G = 3;   // 模数和原根
   int64 power(int64 a, int64 b) {
      int64 res = 1;
      for (a %= MOD; b > 0; b >>= 1) {
         if (b & 1) {
            res = res * a % MOD;
         }
         a = a * a % MOD;
      }
      return res;
   }
   void transform(vector<int64> &a, bool invert) {
      int n = int(a.size());
      for (int i = 1, j = 0; i < n; i++) {   // 位逆序置换
         int bit = n >> 1;
         for (; j & bit; bit >>= 1) {
            j ^= bit;
         }
         j ^= bit;
         if (i < j) {
            swap(a[i], a[j]);
         }
      }
      for (int len = 2; len <= n; len <<= 1) {
         int64 w = power(G, (MOD - 1) / len);
         if (invert) {
            w = power(w, MOD - 2);
         }
         for (int i = 0; i < n; i += len) {
            int64 wn = 1;
            for (int j = 0; j < len / 2; j++) {
               int64 u = a[i + j], v = a[i + j + len / 2] * wn % MOD;
               a[i + j] = u + v < MOD ? u + v : u + v - MOD;
               a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
               wn = wn * w % MOD;
            }
         }
      }
      if (invert) {
         int64 inv = power(n, MOD - 2);
         for (auto &x : a) {
            x = x * inv % MOD;
         }
      }

      return;
   }
}   // namespace ntt
vector<int64> convolution(vector<int64> a, vector<int64> b) {   // 系数要在 [0, MOD) 里
   if (a.empty() || b.empty()) {
      return {};
   }
   int need = int(a.size() + b.size()) - 1, n = 1;
   while (n < need) {
      n <<= 1;
   }
   a.resize(n, 0);
   b.resize(n, 0);
   ntt::transform(a, false);
   ntt::transform(b, false);
   for (int i = 0; i < n; i++) {
      a[i] = a[i] * b[i] % ntt::MOD;
   }
   ntt::transform(a, true);
   a.resize(need);
   return a;
}
$0
// ==== test ====
void solve() {
   int64 mod = ntt::MOD;
   mt19937 rng(2024);
   for (int round = 0; round < 30; round++) {
      int n = int(rng() % 40) + 1, m = int(rng() % 40) + 1;
      vector<int64> a(n), b(m);
      for (auto &x : a) {
         x = int64(rng() % uint32(mod));
      }
      for (auto &x : b) {
         x = int64(rng() % uint32(mod));
      }
      vector<int64> want(n + m - 1, 0);
      for (int i = 0; i < n; i++) {
         for (int j = 0; j < m; j++) {
            want[i + j] = (want[i + j] + a[i] * b[j]) % mod;
         }
      }
      assert(convolution(a, b) == want);
   }
   assert((convolution({1, 1}, {1, 1}) == vector<int64>{1, 2, 1}));
   assert(convolution({}, {1}).empty());

   return;
}
