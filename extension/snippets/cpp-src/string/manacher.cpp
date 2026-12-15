// prefix: manacher
// description: Manacher 回文：O(n) 算出以每个位置为中心最多能向外扩多远。用法：auto [d1, d2] = manacher(s); d1[i] 是以 i 为中心的奇回文个数（最长长度 2*d1[i]-1），d2[i] 是以 s[i-1]、s[i] 之间为中心的偶回文个数（最长长度 2*d2[i]）
// scope: global
// ==== snippet ====
// Manacher：d1 奇数长度，d2 偶数长度（中心在 i - 1 和 i 之间）
pair<vector<int>, vector<int>> manacher(const string &s) {
   int n = int(s.size());
   vector<int> d1(n, 0), d2(n, 0);
   for (int i = 0, l = 0, r = -1; i < n; i++) {
      int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
      while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) {
         k++;
      }
      d1[i] = k;
      if (i + k - 1 > r) {
         l = i - k + 1;
         r = i + k - 1;
      }
   }
   for (int i = 0, l = 0, r = -1; i < n; i++) {
      int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
      while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) {
         k++;
      }
      d2[i] = k;
      if (i + k - 1 > r) {
         l = i - k;
         r = i + k - 1;
      }
   }
   return {d1, d2};
}
$0
// ==== test ====
void solve() {
   auto [a1, a2] = manacher("abaab");
   assert((a1 == vector<int>{1, 2, 1, 1, 1}) && (a2 == vector<int>{0, 0, 0, 2, 0}));
   mt19937 rng(9);
   for (int it = 0; it < 200; it++) {
      string s(rng() % 15 + 1, 'a');
      for (auto &c : s) {
         c = char('a' + rng() % 2);
      }
      int n = int(s.size());
      auto [d1, d2] = manacher(s);
      for (int i = 0; i < n; i++) {
         int k = 0;
         while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) {
            k++;
         }
         assert(d1[i] == k);
         k = 0;
         while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) {
            k++;
         }
         assert(d2[i] == k);
      }
   }

   return;
}
