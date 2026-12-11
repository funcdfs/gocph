// prefix: distinctSubseq
// description: 不同子序列：一个小写字符串一共能变出多少种不同的子序列（算上空串），对 p 取模。用法：int64 cnt = distinctSubseq(s, 1000000007);
// scope: local
// ==== snippet ====
auto distinctSubseq = [](const string &s, int64 p) -> int64 {
   vector<int64> last(26, -1);   // last[c]：上一次遇到 c 之前一共有多少种子序列
   int64 dp = 1;                 // 空串
   for (char ch : s) {
      int c = ch - 'a';
      int64 pre = dp;
      // 每种都能「接上 ch」或「不接」；接上后和上次以 ch 结尾的重复部分要减掉
      dp = last[c] < 0 ? dp * 2 % p : ((dp * 2 - last[c]) % p + p) % p;
      last[c] = pre;
   }
   return dp;
};$0
// ==== test ====
void solve() {
   SNIPPET
   auto brute = [](const string &s) -> int64 {
      int n = int(s.size());
      set<string> all;
      for (int mask = 0; mask < (1 << n); mask++) {
         string t;
         for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
               t += s[i];
            }
         }
         all.insert(t);
      }
      return int64(all.size());
   };
   for (string s : {"", "a", "abc", "aba", "aaa", "abcabcab", "zzazbz"}) {
      assert(distinctSubseq(s, 1000000007) == brute(s));
   }
   assert(distinctSubseq("abcabcab", 7) == brute("abcabcab") % 7);

   return;
}
