// prefix: minCostFlow
// description: 最小费用最大流：先保证流量最大，再让总费用最小（每条边的费用不能为负）。用法：MinCostFlow<int64> mcf(n); mcf.addEdge(u, v, cap, cost); auto [flow, cost] = mcf.flow(s, t);
// scope: global
// ==== snippet ====
// 最小费用最大流（Dijkstra + 势能，初始边费用非负）：返回 {最大流, 最小费用}
template <class T>
struct MinCostFlow {
   struct Edge {
      int to = 0;
      T cap = 0, cost = 0;
   };
   int n = 0;
   vector<Edge> e;
   vector<vector<int>> g;
   vector<T> h, dis;
   vector<int> pre;

   MinCostFlow() {}
   MinCostFlow(int n_) { init(n_); }
   void init(int n_) {
      n = n_;
      e.clear();
      g.assign(n, {});
   }
   int addEdge(int u, int v, T c, T w) {   // 返回边的编号，e[id ^ 1].cap 是这条边上的流量
      g[u].push_back(int(e.size()));
      e.push_back({v, c, w});
      g[v].push_back(int(e.size()));
      e.push_back({u, 0, -w});
      return int(e.size()) - 2;
   }
   bool dijkstra(int s, int t) {
      const T inf = numeric_limits<T>::max();
      dis.assign(n, inf);
      pre.assign(n, -1);
      priority_queue<pair<T, int>, vector<pair<T, int>>, greater<pair<T, int>>> q;
      dis[s] = 0;
      q.emplace(0, s);
      while (!q.empty()) {
         auto [d, u] = q.top();
         q.pop();
         if (dis[u] != d) {
            continue;
         }
         for (int i : g[u]) {
            auto [v, c, w] = e[i];
            if (c > 0 && dis[v] > d + h[u] - h[v] + w) {
               dis[v] = d + h[u] - h[v] + w;
               pre[v] = i;
               q.emplace(dis[v], v);
            }
         }
      }
      return dis[t] != inf;
   }
   pair<T, T> flow(int s, int t) {
      T f = 0, c = 0;
      h.assign(n, 0);
      while (dijkstra(s, t)) {
         for (int i = 0; i < n; i++) {
            if (dis[i] != numeric_limits<T>::max()) {
               h[i] += dis[i];
            }
         }
         T aug = numeric_limits<T>::max();
         for (int i = t; i != s; i = e[pre[i] ^ 1].to) {
            aug = min(aug, e[pre[i]].cap);
         }
         for (int i = t; i != s; i = e[pre[i] ^ 1].to) {
            e[pre[i]].cap -= aug;
            e[pre[i] ^ 1].cap += aug;
         }
         f += aug;
         c += aug * h[t];
      }
      return {f, c};
   }
};
$0
// ==== test ====
void solve() {
   // 3x3 指派问题：和暴力枚举排列对比
   vector<vector<int64>> cost = {{4, 1, 3}, {2, 0, 5}, {3, 2, 2}};
   int n = 3, s = 2 * n, t = 2 * n + 1;
   MinCostFlow<int64> mcf(2 * n + 2);
   for (int i = 0; i < n; i++) {
      mcf.addEdge(s, i, 1, 0);
      mcf.addEdge(n + i, t, 1, 0);
      for (int j = 0; j < n; j++) {
         mcf.addEdge(i, n + j, 1, cost[i][j]);
      }
   }
   auto [f, c] = mcf.flow(s, t);
   vector<int> p = {0, 1, 2};
   int64 best = numeric_limits<int64>::max();
   do {
      int64 sum = 0;
      for (int i = 0; i < n; i++) {
         sum += cost[i][p[i]];
      }
      best = min(best, sum);
   } while (next_permutation(p.begin(), p.end()));
   assert(f == 3 && c == best && best == 5);
   // 容量不够时只送得出能送的
   MinCostFlow<int64> m2(3);
   m2.addEdge(0, 1, 5, 2);
   m2.addEdge(1, 2, 3, 1);
   m2.addEdge(0, 2, 1, 10);
   auto [f2, c2] = m2.flow(0, 2);
   assert(f2 == 4 && c2 == 3 * 3 + 10);

   return;
}
