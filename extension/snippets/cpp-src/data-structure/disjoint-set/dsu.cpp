// prefix: dsu
// description: 并查集：合并两个集合、判断两个点是否连通、查集合大小。用法：DSU dsu(n); dsu.merge(a, b); dsu.same(a, b); dsu.size(a)
// scope: global
// ==== snippet ====
struct DSU {
   vector<int> f, siz;   // father and size

   DSU() {}
   DSU(int n) { init(n); }   // DSU dsu(n);
   void init(int n) {
      f.resize(n);
      iota(f.begin(), f.end(), 0);
      siz.assign(n, 1);
   }
   int find(int x) {   // dsu.find(i) == i 说明 i 是根
      while (x != f[x]) {
         x = f[x] = f[f[x]];
      }
      return x;
   }
   bool same(int x, int y) { return find(x) == find(y); }
   bool merge(int x, int y) {   // 已经在一个集合里返回 false
      x = find(x);
      y = find(y);
      if (x == y) {
         return false;
      }
      if (siz[x] < siz[y]) {
         swap(x, y);
      }
      siz[x] += siz[y];
      f[y] = x;
      return true;
   }
   int size(int x) { return siz[find(x)]; }
};
$0
// ==== test ====
void solve() {
   DSU dsu(5);
   assert(dsu.merge(0, 1));
   assert(dsu.merge(1, 2));
   assert(!dsu.merge(0, 2));
   assert(dsu.same(0, 2) && !dsu.same(0, 3));
   assert(dsu.size(2) == 3 && dsu.size(4) == 1);

   return;
}
