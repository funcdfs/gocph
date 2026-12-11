// prefix: knap01
// description: 0-1 背包：每件东西最多拿一次，容量有限，求能拿到的最大价值。w[i] 重量、v[i] 价值，算完 dp[j] 是容量不超过 j 时的最大价值
// scope: local
// ==== snippet ====
// dp[j]：用掉不超过 j 的容量能拿到的最大价值
vector<int64> dp(${1:W} + 1, 0);
for (int i = 0; i < int(${2:w}.size()); i++) {
   for (int j = ${1:W}; j >= ${2:w}[i]; j--) {   // 倒着枚举，每件只用一次
      dp[j] = max(dp[j], dp[j - ${2:w}[i]] + ${3:v}[i]);
   }
}
$0
// ==== test ====
void solve() {
   int W = 10;
   vector<int> w = {5, 4, 6, 3};
   vector<int64> v = {10, 40, 30, 50};
   SNIPPET
   assert(dp[W] == 90);
   assert(dp[3] == 50 && dp[7] == 90 && dp[2] == 0);

   return;
}
