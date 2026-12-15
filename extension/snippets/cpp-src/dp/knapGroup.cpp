// prefix: knapGroup
// description: 分组背包：物品分成几组，每组最多拿一件，求能拿到的最大价值。用法：groups[g] 是第 g 组，每项是 {重量, 价值}；int64 best = knapGroup(groups, W);
// scope: local
// ==== snippet ====
auto knapGroup = [](const vector<vector<pair<int, int64>>> &groups, int W) -> int64 {
   vector<int64> dp(W + 1, 0);
   for (auto &g : groups) {
      for (int x = W; x >= 0; x--) {   // 容量在外层、组内物品在内层，保证每组只拿一件
         for (auto [cw, cv] : g) {
            if (cw <= x) {
               dp[x] = max(dp[x], dp[x - cw] + cv);
            }
         }
      }
   }
   return dp[W];
};$0
// ==== test ====
void solve() {
   SNIPPET
   vector<vector<pair<int, int64>>> groups = {{{1, 2}, {2, 3}}, {{3, 4}, {4, 5}}, {{2, 3}}};
   assert(knapGroup(groups, 5) == 7);
   assert(knapGroup(groups, 9) == 11);
   assert(knapGroup(groups, 0) == 0);

   return;
}
