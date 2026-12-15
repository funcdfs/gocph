// prefix: zFunc
// description: Z 函数：z[i] 是「从 i 开始的后缀」和「整个字符串」的最长公共前缀长度，O(n)，z[0] = n。例如 abacaba -> 7 0 1 0 3 0 1。用法：auto z = zFunc(s);
// scope: global
// ==== snippet ====
// Z 函数：z[i] = lcp(s[i:], s)，z[0] = n
vector<int> zFunc(const string &s) {
   int n = int(s.size());
   vector<int> z(n, 0);
   if (n > 0) {
      z[0] = n;
   }
   for (int i = 1, l = 0, r = 0; i < n; i++) {   // [l, r) 是目前右端最远的匹配段
      if (i < r) {
         z[i] = min(r - i, z[i - l]);
      }
      while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
         z[i]++;
      }
      if (i + z[i] > r) {
         l = i;
         r = i + z[i];
      }
   }
   return z;
}
$0
// ==== test ====
void solve() {
   assert((zFunc("abacaba") == vector<int>{7, 0, 1, 0, 3, 0, 1}));
   assert((zFunc("aaaa") == vector<int>{4, 3, 2, 1}));
   assert(zFunc("").empty());
   mt19937 rng(5);
   for (int it = 0; it < 200; it++) {
      string s(rng() % 15 + 1, 'a');
      for (auto &c : s) {
         c = char('a' + rng() % 2);
      }
      int n = int(s.size());
      auto z = zFunc(s);
      for (int i = 0; i < n; i++) {
         int k = 0;
         while (i + k < n && s[k] == s[i + k]) {
            k++;
         }
         assert(z[i] == k);
      }
   }

   return;
}
