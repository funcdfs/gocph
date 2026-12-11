// prefix: knapBounded
// description: 多重背包：第 i 种东西最多拿 cnt[i] 个，求能拿到的最大价值。把 cnt 拆成 1、2、4…… 个一包，再按 0-1 背包做。用法：int64 best = knapBounded(w, v, cnt, W);
// scope: local
// ==== snippet ====
auto knapBounded = [](const vector<int> &w, const vector<int64> &v, const vector<int> &cnt, int W) -> int64 {
   vector<int64> dp(W + 1, 0);
   for (int i = 0; i < int(w.size()); i++) {
      for (int c = cnt[i], k = 1; c > 0; k = min(k * 2, c)) {   // 这一包装 k 个
         int64 kw = int64(w[i]) * k;
         for (int x = W; x >= kw; x--) {
            dp[x] = max(dp[x], dp[x - kw] + v[i] * k);
         }
         c -= k;
      }
   }
   return dp[W];
};$0
// ==== test ====
void solve() {
   SNIPPET
   vector<int> w = {2, 3, 4};
   vector<int64> v = {3, 5, 7};
   vector<int> cnt = {3, 2, 1};
   for (int W = 0; W <= 20; W++) {
      int64 want = 0;
      for (int a = 0; a <= cnt[0]; a++) {
         for (int b = 0; b <= cnt[1]; b++) {
            for (int c = 0; c <= cnt[2]; c++) {
               if (a * w[0] + b * w[1] + c * w[2] <= W) {
                  want = max(want, a * v[0] + b * v[1] + c * v[2]);
               }
            }
         }
      }
      assert(knapBounded(w, v, cnt, W) == want);
   }

   return;
}
