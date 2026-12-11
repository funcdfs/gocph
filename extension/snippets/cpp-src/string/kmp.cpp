// prefix: kmp
// description: KMP：在 text 里找出 pattern 出现的所有起点，允许重叠，O(n + m)。用法：auto pos = kmp(text, pattern); 附带前缀函数 prefixFunction(s)
// scope: global
// ==== snippet ====
// 前缀函数：pi[i] 是 s[0..i] 最长的「既是真前缀又是后缀」的长度，例如 aabaaab -> 0 1 0 1 2 2 3
vector<int> prefixFunction(const string &s) {
   int n = int(s.size());
   vector<int> pi(n, 0);
   for (int i = 1; i < n; i++) {
      int j = pi[i - 1];
      while (j > 0 && s[i] != s[j]) {
         j = pi[j - 1];
      }
      if (s[i] == s[j]) {
         j++;
      }
      pi[i] = j;
   }
   return pi;
}
// KMP：pattern 在 text 中所有出现位置的起始下标
vector<int> kmp(const string &text, const string &pattern) {
   int n = int(text.size()), m = int(pattern.size());
   vector<int> res;
   if (m == 0) {
      return res;
   }
   auto pi = prefixFunction(pattern);
   for (int i = 0, j = 0; i < n; i++) {
      while (j > 0 && text[i] != pattern[j]) {
         j = pi[j - 1];
      }
      if (text[i] == pattern[j]) {
         j++;
      }
      if (j == m) {
         res.push_back(i - m + 1);
         j = pi[j - 1];
      }
   }
   return res;
}
$0
// ==== test ====
void solve() {
   assert((prefixFunction("aabaaab") == vector<int>{0, 1, 0, 1, 2, 2, 3}));
   assert((kmp("abababa", "aba") == vector<int>{0, 2, 4}));
   assert((kmp("aaaa", "aa") == vector<int>{0, 1, 2}));
   assert(kmp("abc", "d").empty() && kmp("ab", "abc").empty());
   mt19937 rng(3);
   for (int it = 0; it < 200; it++) {
      string t(rng() % 20, 'a'), p(rng() % 4 + 1, 'a');
      for (auto &c : t) {
         c = char('a' + rng() % 2);
      }
      for (auto &c : p) {
         c = char('a' + rng() % 2);
      }
      vector<int> want;
      for (int i = 0; i + int(p.size()) <= int(t.size()); i++) {
         if (t.compare(size_t(i), p.size(), p) == 0) {
            want.push_back(i);
         }
      }
      assert(kmp(t, p) == want);
   }

   return;
}
