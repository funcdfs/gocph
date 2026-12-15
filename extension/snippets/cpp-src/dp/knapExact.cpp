// prefix: knapExact
// description: 0-1 背包恰好装满版：每件东西最多拿一次，问「恰好用掉 x 的容量」最多能得到多少价值。用法：auto dp = knapExact(w, v, W); dp[x] 为 -1 表示 x 凑不出来
// scope: local
// ==== snippet ====
auto knapExact = [](const vector<int> &w, const vector<int64> &v, int W) -> vector<int64> {
   vector<int64> dp(W + 1, -1);   // dp[x]：恰好用掉 x 的容量时的最大价值，-1 表示凑不出
   dp[0] = 0;
   for (int i = 0; i < int(w.size()); i++) {
      for (int x = W; x >= w[i]; x--) {
         if (dp[x - w[i]] >= 0) {
            dp[x] = max(dp[x], dp[x - w[i]] + v[i]);
         }
      }
   }
   return dp;
};$0
// ==== test ====
void solve() {
   SNIPPET
   auto dp = knapExact({2, 3, 5}, {3, 4, 10}, 9);
   assert((dp == vector<int64>{0, -1, 3, 4, -1, 10, -1, 13, 14, -1}));

   return;
}
