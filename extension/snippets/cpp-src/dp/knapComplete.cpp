// prefix: knapComplete
// description: 完全背包：每种东西想拿几个就拿几个，容量有限，求能拿到的最大价值。用法：int64 best = knapComplete(w, v, W);
// scope: local
// ==== snippet ====
auto knapComplete = [](const vector<int> &w, const vector<int64> &v, int W) -> int64 {
   vector<int64> dp(W + 1, 0);
   for (int i = 0; i < int(w.size()); i++) {
      for (int x = w[i]; x <= W; x++) {   // 和 0-1 背包只差在这里：正着枚举
         dp[x] = max(dp[x], dp[x - w[i]] + v[i]);
      }
   }
   return dp[W];
};$0
// ==== test ====
void solve() {
   SNIPPET
   assert(knapComplete({1, 3, 4}, {15, 50, 60}, 8) == 130);
   assert(knapComplete({5}, {10}, 4) == 0);

   return;
}
