// prefix: minRep
// description: 最小表示法：字符串可以循环移动，在所有移动结果里找字典序最小的那个，O(n)。用法：string t = minRep(s);
// scope: global
// ==== snippet ====
// 最小表示法：i、j 是两个候选起点，k 是已经比较相等的长度
string minRep(const string &s) {
   int n = int(s.size());
   string t = s + s;
   int i = 0, j = 1, k = 0;
   while (i < n && j < n && k < n) {
      char a = t[i + k], b = t[j + k];
      if (a == b) {
         k++;
         continue;
      }
      if (a > b) {   // 以 i 到 i + k 开头的都不可能是答案
         i += k + 1;
      } else {
         j += k + 1;
      }
      if (i == j) {
         j++;
      }
      k = 0;
   }
   return t.substr(size_t(min(i, j)), size_t(n));
}
$0
// ==== test ====
void solve() {
   assert(minRep("bca") == "abc");
   assert(minRep("cabab") == "ababc");
   mt19937 rng(13);
   for (int it = 0; it < 200; it++) {
      string s(rng() % 10 + 1, 'a');
      for (auto &c : s) {
         c = char('a' + rng() % 2);
      }
      string best = s;
      for (size_t r = 0; r < s.size(); r++) {
         best = min(best, s.substr(r) + s.substr(0, r));
      }
      assert(minRep(s) == best);
   }

   return;
}
