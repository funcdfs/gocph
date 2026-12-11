// prefix: hld
// description: 树链剖分：给树重新编号，让两点之间的路径和一个点的子树都变成几段连续区间，再交给线段树 / 树状数组做路径修改、路径求和。用法：HLD h(g, root); h.path(u, v) 返回若干段 [l, r)；h.subtree(v) 返回子树区间 [l, r)；h.lca(u, v)；点 v 的新下标是 h.id[v]
// scope: global
// ==== snippet ====
// 重链剖分：id[v] 是 v 的新编号，同一条重链上的点编号连续，子树也连续
struct HLD {
   vector<int> siz, dep, pa, son, top, id;

   HLD(const vector<vector<int>> &g, int root) {
      int n = int(g.size());
      siz.assign(n, 1);
      dep.assign(n, 0);
      pa.assign(n, -1);
      son.assign(n, -1);
      top.assign(n, 0);
      id.assign(n, 0);
      auto dfs1 = [&](this auto &&self, int u, int p) -> void {   // 子树大小、重儿子
         pa[u] = p;
         for (int v : g[u]) {
            if (v != p) {
               dep[v] = dep[u] + 1;
               self(v, u);
               siz[u] += siz[v];
               if (son[u] == -1 || siz[v] > siz[son[u]]) {
                  son[u] = v;
               }
            }
         }
      };
      dfs1(root, -1);
      int timer = 0;
      auto dfs2 = [&](this auto &&self, int u, int t) -> void {   // 先走重儿子，重链编号连续
         top[u] = t;
         id[u] = timer++;
         if (son[u] != -1) {
            self(son[u], t);
         }
         for (int v : g[u]) {
            if (v != pa[u] && v != son[u]) {
               self(v, v);
            }
         }
      };
      dfs2(root, root);
   }
   vector<pair<int, int>> path(int u, int v) {   // u 到 v 路径拆成的若干段 [l, r)
      vector<pair<int, int>> segs;
      while (top[u] != top[v]) {
         if (dep[top[u]] < dep[top[v]]) {
            swap(u, v);
         }
         segs.push_back({id[top[u]], id[u] + 1});
         u = pa[top[u]];
      }
      if (dep[u] > dep[v]) {
         swap(u, v);
      }
      segs.push_back({id[u], id[v] + 1});
      return segs;
   }
   pair<int, int> subtree(int v) { return {id[v], id[v] + siz[v]}; }
   int lca(int u, int v) {
      while (top[u] != top[v]) {
         if (dep[top[u]] < dep[top[v]]) {
            swap(u, v);
         }
         u = pa[top[u]];
      }
      return dep[u] < dep[v] ? u : v;
   }
};
$0
// ==== test ====
void solve() {
   int n = 10;
   vector<int> par = {-1, 0, 0, 1, 1, 3, 3, 2, 7, 7};
   vector<vector<int>> g(n);
   for (int v = 1; v < n; v++) {
      g[v].push_back(par[v]);
      g[par[v]].push_back(v);
   }
   HLD h(g, 0);
   auto anc = [&](int u, int v) {   // u 是不是 v 的祖先（含自己）
      for (int x = v; x != -1; x = par[x]) {
         if (x == u) {
            return true;
         }
      }
      return false;
   };
   for (int u = 0; u < n; u++) {
      auto [l, r] = h.subtree(u);
      for (int v = 0; v < n; v++) {
         assert(anc(u, v) == (l <= h.id[v] && h.id[v] < r));
      }
      for (int v = 0; v < n; v++) {
         int w = v;
         while (!anc(w, u)) {
            w = par[w];
         }
         assert(h.lca(u, v) == w);
         set<int> want;   // 暴力路径上的点
         for (int x = u; x != w; x = par[x]) {
            want.insert(h.id[x]);
         }
         for (int x = v; x != w; x = par[x]) {
            want.insert(h.id[x]);
         }
         want.insert(h.id[w]);
         set<int> got;
         int total = 0;
         for (auto [a, b] : h.path(u, v)) {
            for (int i = a; i < b; i++) {
               got.insert(i);
            }
            total += b - a;
         }
         assert(got == want && total == int(want.size()));
      }
   }

   return;
}
