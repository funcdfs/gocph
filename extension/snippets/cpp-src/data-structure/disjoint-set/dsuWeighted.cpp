// prefix: dsuWeighted
// description: 带权并查集：除了判断「是不是一伙的」，还记着每个点和老大差了多少。用法：DSUWeighted d(n); d.merge(x, y, k) 声明「x 减 y 等于 k」，和之前的信息矛盾时返回 false；d.same(x, y) 后 d.diff(x, y) 就是 x 减 y
// scope: global
// ==== snippet ====
struct DSUWeighted {
   vector<int> f, siz;   // father and size
   vector<int64> w;      // w[x]：x 减 f[x]；find 之后就是 x 减老大

   DSUWeighted() {}
   DSUWeighted(int n) { init(n); }   // DSUWeighted d(n);
   void init(int n) {
      f.resize(n);
      iota(f.begin(), f.end(), 0);
      siz.assign(n, 1);
      w.assign(n, 0);
   }
   int find(int x) {
      if (f[x] == x) {
         return x;
      }
      int root = find(f[x]);
      w[x] += w[f[x]];   // 自己那一段 + 父节点到老大那一段
      f[x] = root;
      return root;
   }
   bool same(int x, int y) { return find(x) == find(y); }
   bool merge(int x, int y, int64 k) {   // x - y = k；矛盾返回 false
      int rx = find(x), ry = find(y);
      if (rx == ry) {
         return w[x] - w[y] == k;
      }
      if (siz[rx] < siz[ry]) {   // 把小的挂到大的下面
         swap(rx, ry);
         swap(x, y);
         k = -k;
      }
      f[ry] = rx;
      w[ry] = w[x] - w[y] - k;   // ry - rx
      siz[rx] += siz[ry];
      return true;
   }
   int64 diff(int x, int y) {   // 要求 same(x, y)，返回 x - y
      find(x);
      find(y);
      return w[x] - w[y];
   }
};
$0
// ==== test ====
void solve() {
   DSUWeighted d(6);
   assert(d.merge(0, 1, 3));    // 0 - 1 = 3
   assert(d.merge(2, 1, -2));   // 2 - 1 = -2
   assert(d.merge(3, 4, 5));
   assert(d.merge(4, 2, 1));    // 4 - 2 = 1
   assert(d.same(0, 3) && !d.same(0, 5));
   // 设 1 = 0：0 = 3, 2 = -2, 4 = -1, 3 = 4
   assert(d.diff(0, 2) == 5);
   assert(d.diff(3, 0) == 1);
   assert(d.merge(3, 1, 4));
   assert(!d.merge(3, 1, 5));

   return;
}
