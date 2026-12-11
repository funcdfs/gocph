// prefix: cntLIS
// description: 最长上升子序列有多少种（按下标算），对 p 取模，顺便返回长度，O(n^2)，n 在几千以内够用。用法：auto [len, ways] = cntLIS(a, 1000000007);
// scope: local
// ==== snippet ====
auto cntLIS = [](const vector<int64> &a, int64 p) -> pair<int, int64> {
   int n = int(a.size());
   vector<int> f(n, 1);      // 以 a[i] 结尾的最长长度
   vector<int64> c(n, 1);    // 对应的方案数
   int len = 0;
   for (int i = 0; i < n; i++) {
      for (int j = 0; j < i; j++) {
         if (a[j] < a[i]) {
            if (f[j] + 1 > f[i]) {
               f[i] = f[j] + 1;
               c[i] = c[j];
            } else if (f[j] + 1 == f[i]) {
               c[i] = (c[i] + c[j]) % p;
            }
         }
      }
      len = max(len, f[i]);
   }
   int64 ways = 0;
   for (int i = 0; i < n; i++) {
      if (f[i] == len) {
         ways = (ways + c[i]) % p;
      }
   }
   return {len, ways};
};$0
// ==== test ====
void solve() {
   SNIPPET
   auto [l1, w1] = cntLIS({1, 3, 5, 4, 7}, 1000000007);
   assert(l1 == 4 && w1 == 2);
   auto [l2, w2] = cntLIS({2, 2, 2, 2, 2}, 1000000007);
   assert(l2 == 1 && w2 == 5);
   auto [l3, w3] = cntLIS({}, 1000000007);
   assert(l3 == 0 && w3 == 0);

   return;
}
