// prefix: dsuRollback
// description: 可撤销并查集：普通的并查集，但能把最近几次合并撤销回去（不做路径压缩）。用法：DSURollback d(n); int t = d.snapshot(); d.merge(a, b); d.rollback(t) 回到合并之前
// scope: global
// ==== snippet ====
struct DSURollback {
   vector<int> f, siz;   // father and size
   vector<int> his;      // 每次合并时被接到别人下面的那个根

   DSURollback() {}
   DSURollback(int n) { init(n); }   // DSURollback d(n);
   void init(int n) {
      f.resize(n);
      iota(f.begin(), f.end(), 0);
      siz.assign(n, 1);
      his.clear();
   }
   int find(int x) {
      while (x != f[x]) {
         x = f[x];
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
      his.push_back(y);
      return true;
   }
   int size(int x) { return siz[find(x)]; }
   int snapshot() { return int(his.size()); }
   void rollback(int t) {   // 撤销到 snapshot() == t 的时候
      while (int(his.size()) > t) {
         int y = his.back();
         his.pop_back();
         siz[f[y]] -= siz[y];
         f[y] = y;
      }

      return;
   }
};
$0
// ==== test ====
void solve() {
   DSURollback d(5);
   assert(d.merge(0, 1));
   int t = d.snapshot();
   assert(d.merge(1, 2));
   assert(d.merge(3, 4));
   assert(!d.merge(0, 2));
   assert(d.same(0, 2) && d.size(0) == 3);
   d.rollback(t);
   assert(d.same(0, 1) && !d.same(0, 2) && !d.same(3, 4));
   assert(d.size(0) == 2 && d.size(2) == 1);

   return;
}
