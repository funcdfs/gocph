// prefix: digitDP
// description: 数位 DP 模板：统计 1 到 n 之间满足条件的数有多少个。默认条件是「相邻两位数字不能相同」，换题目时改写标了 TODO 的几行。用法：int64 cnt = digitDP(n); 区间 [l, r] 用 digitDP(r) - digitDP(l - 1)
// scope: local
// ==== snippet ====
auto digitDP = [](int64 n) -> int64 {
   if (n <= 0) {
      return 0;
   }
   string s = to_string(n);   // 从高位到低位
   int len = int(s.size());
   const int S = 11;          // 状态：0..9 是上一位填的数字，10 表示还在前导零里
   vector<vector<int64>> memo(len, vector<int64>(S, -1));
   // 从第 pos 位开始填；tight 表示前面每一位都和 n 相同，这一位的上界受 n 限制
   auto dfs = [&](this auto &&self, int pos, bool tight, int state) -> int64 {
      if (pos == len) {
         return state == 10 ? 0 : 1;   // TODO：一位都没填是数字 0 不算；state 不满足条件就返回 0
      }
      if (!tight && memo[pos][state] >= 0) {
         return memo[pos][state];
      }
      int hi = tight ? s[pos] - '0' : 9;
      int64 res = 0;
      for (int d = 0; d <= hi; d++) {
         if (d == state) {
            continue;   // TODO：不合法的转移在这里跳过，默认是「不能和上一位相同」
         }
         int ns = (state == 10 && d == 0) ? 10 : d;   // 前面全是 0 又填 0：还没真正开始
         res += self(pos + 1, tight && d == hi, ns);
      }
      if (!tight) {
         memo[pos][state] = res;
      }
      return res;
   };
   return dfs(0, true, 10);
};$0
// ==== test ====
void solve() {
   SNIPPET
   auto good = [](int64 x) -> bool {
      string t = to_string(x);
      for (int i = 1; i < int(t.size()); i++) {
         if (t[i] == t[i - 1]) {
            return false;
         }
      }
      return true;
   };
   int64 cnt = 0;
   for (int64 n = 1; n <= 3000; n++) {
      cnt += good(n);
      assert(digitDP(n) == cnt);
   }
   assert(digitDP(0) == 0);

   return;
}
