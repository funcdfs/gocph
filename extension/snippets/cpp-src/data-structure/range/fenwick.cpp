// prefix: fenwick
// description: 树状数组：支持「给某个位置加一个数」和「查询前缀和」，两者都是 O(log n)。用法：Fenwick<int64> f(n); f.add(i, v); f.sum(r) 是 [0, r) 的和; f.sum(l, r) 是 [l, r) 的和（下标从 0 开始）
// scope: global
// ==== snippet ====
template <class T>
struct Fenwick {
   int n = 0;
   vector<T> a;

   Fenwick(int n_ = 0) { init(n_); }   // Fenwick<int64> f(n);
   void init(int n_) {
      n = n_;
      a.assign(n, T{});
   }
   void add(int x, const T &v) {   // a[x] += v
      for (int i = x + 1; i <= n; i += i & -i) {
         a[i - 1] = a[i - 1] + v;
      }

      return;
   }
   T sum(int x) {   // [0, x) 的和
      T ans{};
      for (int i = x; i > 0; i -= i & -i) {
         ans = ans + a[i - 1];
      }
      return ans;
   }
   T sum(int l, int r) { return sum(r) - sum(l); }   // [l, r) 的和
   int select(const T &k) {   // 最大的 x 使得 sum(x) <= k（要求元素非负）
      int x = 0;
      T cur{};
      for (int i = int(bit_floor(unsigned(max(n, 1)))); i; i /= 2) {
         if (x + i <= n && !(k < cur + a[x + i - 1])) {
            x += i;
            cur = cur + a[x - 1];
         }
      }
      return x;
   }
};
$0
// ==== test ====
void solve() {
   int n = 10;
   Fenwick<int64> f(n);
   vector<int64> b(n, 0);
   for (int t = 0; t < 50; t++) {
      int i = (t * 7) % n;
      int64 v = t % 5;
      f.add(i, v);
      b[i] += v;
      int l = (t * 3) % n, r = (t * 5) % (n + 1);
      if (l > r) {
         swap(l, r);
      }
      assert(f.sum(l, r) == accumulate(b.begin() + l, b.begin() + r, int64(0)));
   }
   for (int64 k = 0; k <= 200; k += 7) {
      int x = 0;
      while (x < n && accumulate(b.begin(), b.begin() + x + 1, int64(0)) <= k) {
         x++;
      }
      assert(f.select(k) == x);
   }

   return;
}
