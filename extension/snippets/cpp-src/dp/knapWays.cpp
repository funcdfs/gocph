// prefix: knapWays
// description: 0-1 背包数方案：每件东西最多拿一次，问「恰好用掉 x 的容量」有几种拿法，对 p 取模。用法：auto dp = knapWays(w, W, 1000000007); dp[x] 就是方案数
// scope: local
// ==== snippet ====
auto knapWays = [](const vector<int> &w, int W, int64 p) -> vector<int64> {
   vector<int64> dp(W + 1, 0);
   dp[0] = 1;
   for (int x : w) {
      for (int j = W; j >= x; j--) {
         dp[j] = (dp[j] + dp[j - x]) % p;
      }
   }
   return dp;
};$0
// ==== test ====
void solve() {
   SNIPPET
   auto dp = knapWays({1, 2, 3, 3}, 9, 1000000007);
   assert((dp == vector<int64>{1, 1, 1, 3, 2, 2, 3, 1, 1, 1}));

   return;
}
