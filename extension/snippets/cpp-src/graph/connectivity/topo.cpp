// prefix: topo
// description: 拓扑排序：把有向图排成一个顺序，让每条边都从前面指向后面。用法：auto order = topo(g); 图里有环时返回空数组
// scope: global
// ==== snippet ====
// 拓扑排序（Kahn）：g[u] 是 u 指向的点；有环返回空数组
vector<int> topo(const vector<vector<int>> &g) {
   int n = int(g.size());
   vector<int> deg(n, 0), order;
   for (auto &vs : g) {
      for (int v : vs) {
         deg[v]++;
      }
   }
   for (int i = 0; i < n; i++) {
      if (deg[i] == 0) {
         order.push_back(i);
      }
   }
   for (int i = 0; i < int(order.size()); i++) {
      for (int v : g[order[i]]) {
         if (--deg[v] == 0) {
            order.push_back(v);
         }
      }
   }
   if (int(order.size()) < n) {
      return {};
   }
   return order;
}
$0
// ==== test ====
void solve() {
   vector<vector<int>> g = {{1, 2}, {3}, {3}, {}, {0}};
   auto order = topo(g);
   assert(int(order.size()) == 5);
   vector<int> pos(5, 0);
   for (int i = 0; i < 5; i++) {
      pos[order[i]] = i;
   }
   for (int u = 0; u < 5; u++) {
      for (int v : g[u]) {
         assert(pos[u] < pos[v]);
      }
   }
   g[3].push_back(4);   // 0->1->3->4->0 成环
   assert(topo(g).empty());

   return;
}
