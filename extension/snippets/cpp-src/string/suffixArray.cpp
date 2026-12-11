// prefix: suffixArray
// description: 后缀数组：把字符串的所有后缀按字典序排好，O(n log n)。用法：auto sa = suffixArray(s); sa[i] 是排第 i 的后缀的起点；auto lcp = lcpArray(s, sa); lcp[i] 是 sa[i] 和 sa[i+1] 两个后缀的最长公共前缀；rank 用 rk[sa[i]] = i 求
// scope: global
// ==== snippet ====
// 后缀数组（倍增 + 计数排序）
vector<int> suffixArray(const string &s) {
   int n = int(s.size());
   vector<int> sa(n, 0), rk(n, 0), tmp(n, 0), cnt(max(n, 256) + 1, 0);
   for (int i = 0; i < n; i++) {
      sa[i] = i;
      rk[i] = (unsigned char)s[i];
   }
   sort(sa.begin(), sa.end(), [&](int a, int b) { return rk[a] < rk[b]; });
   for (int k = 1; n > 1; k <<= 1) {
      // 先按第二关键字（i + k 的排名）排：超出末尾的最小
      int p = 0;
      for (int i = n - k; i < n; i++) {
         tmp[p++] = i;
      }
      for (int i = 0; i < n; i++) {
         if (sa[i] >= k) {
            tmp[p++] = sa[i] - k;
         }
      }
      // 再按第一关键字稳定计数排序
      fill(cnt.begin(), cnt.end(), 0);
      for (int i = 0; i < n; i++) {
         cnt[rk[i]]++;
      }
      for (int i = 1; i < int(cnt.size()); i++) {
         cnt[i] += cnt[i - 1];
      }
      for (int i = n - 1; i >= 0; i--) {
         sa[--cnt[rk[tmp[i]]]] = tmp[i];
      }
      // 重新算排名
      tmp[sa[0]] = 0;
      for (int i = 1; i < n; i++) {
         int a = sa[i - 1], b = sa[i];
         bool same = rk[a] == rk[b] && (a + k < n ? rk[a + k] : -1) == (b + k < n ? rk[b + k] : -1);
         tmp[b] = tmp[a] + (same ? 0 : 1);
      }
      swap(rk, tmp);
      if (rk[sa[n - 1]] == n - 1) {
         break;
      }
   }
   return sa;
}
// lcp[i]：后缀 sa[i] 和 sa[i + 1] 的最长公共前缀（Kasai，O(n)）
vector<int> lcpArray(const string &s, const vector<int> &sa) {
   int n = int(s.size());
   vector<int> rk(n, 0), lcp(max(n - 1, 0), 0);
   for (int i = 0; i < n; i++) {
      rk[sa[i]] = i;
   }
   for (int i = 0, k = 0; i < n; i++) {
      if (k > 0) {
         k--;
      }
      if (rk[i] == n - 1) {
         k = 0;
         continue;
      }
      int j = sa[rk[i] + 1];
      while (i + k < n && j + k < n && s[i + k] == s[j + k]) {
         k++;
      }
      lcp[rk[i]] = k;
   }
   return lcp;
}
$0
// ==== test ====
void solve() {
   assert((suffixArray("banana") == vector<int>{5, 3, 1, 0, 4, 2}));
   assert((lcpArray("banana", suffixArray("banana")) == vector<int>{1, 3, 0, 0, 2}));
   assert((suffixArray("a") == vector<int>{0}) && suffixArray("").empty());
   mt19937 rng(11);
   for (int it = 0; it < 200; it++) {
      string s(rng() % 20 + 1, 'a');
      for (auto &c : s) {
         c = char('a' + rng() % 3);
      }
      int n = int(s.size());
      vector<int> want(n);
      iota(want.begin(), want.end(), 0);
      sort(want.begin(), want.end(), [&](int a, int b) { return s.substr(size_t(a)) < s.substr(size_t(b)); });
      auto sa = suffixArray(s);
      assert(sa == want);
      auto lcp = lcpArray(s, sa);
      for (int i = 0; i + 1 < n; i++) {
         int k = 0;
         while (sa[i] + k < n && sa[i + 1] + k < n && s[sa[i] + k] == s[sa[i + 1] + k]) {
            k++;
         }
         assert(lcp[i] == k);
      }
   }

   return;
}
