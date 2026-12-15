// prefix: dfs
// description: 递归 dfs（C++23 写法，lambda 里用 self 调用自己），默认是树上遍历：g 是邻接表，fa 是父节点，从根 0 出发。
// scope: local
// ==== snippet ====
auto dfs = [&](this auto &&self, int u, int fa) -> void {
   $0
   for (int v : ${1:g}[u]) {
      if (v != fa) {
         self(v, u);
      }
   }

   return;
};
dfs(${2:0}, -1);
// ==== test ====
void solve() {
   vector<vector<int>> g = {{1, 2}, {0}, {0, 3}, {2}};
   SNIPPET
   int sz = 0;
   auto cnt = [&](this auto &&self, int u, int fa) -> void {
      sz++;
      for (int v : g[u]) {
         if (v != fa) {
            self(v, u);
         }
      }

      return;
   };
   cnt(0, -1);
   assert(sz == 4);

   return;
}
