// prefix: combinations
// description: 从 0..n-1 里挑 k 个，按字典序把所有挑法一个不落地列出来。用法：combinations(n, k, [&](const vector<int> &idx) { ... }); idx 是挑出来的下标（从小到大）
// scope: local
// ==== snippet ====
auto combinations = [](int n, int k, auto &&fn) -> void {
   vector<int> idx(k, 0);
   auto dfs = [&](this auto &&self, int pos, int from) -> void {
      if (pos == k) {
         fn(idx);
         return;
      }
      for (int i = from; i <= n - (k - pos); i++) {
         idx[pos] = i;
         self(pos + 1, i + 1);
      }
   };
   dfs(0, 0);

   return;
};$0
// ==== test ====
void solve() {
   SNIPPET
   vector<vector<int>> all;
   combinations(4, 2, [&](const vector<int> &idx) { all.push_back(idx); });
   assert((all == vector<vector<int>>{{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}}));
   int cnt = 0;
   combinations(6, 3, [&](const vector<int> &) { cnt++; });
   assert(cnt == 20);
   combinations(3, 0, [&](const vector<int> &idx) { assert(idx.empty()); cnt++; });
   assert(cnt == 21);

   return;
}
