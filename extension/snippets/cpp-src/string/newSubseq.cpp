// prefix: newSubseq
// description: 子序列判断：预处理 s 后，每次 O(|t|) 回答 t 是不是 s 的子序列（顺序一致、不要求连续），s 很长、查询很多时用。只支持小写字母。用法：auto isSub = newSubseq(s); isSub(t)
// scope: global
// ==== snippet ====
// nxt[i][c]：从位置 i（含）往后字符 c 第一次出现的位置，没有就是 n
auto newSubseq(const string &s) {
   int n = int(s.size());
   vector<array<int, 26>> nxt(n + 1);
   nxt[n].fill(n);
   for (int i = n - 1; i >= 0; i--) {
      nxt[i] = nxt[i + 1];
      nxt[i][s[i] - 'a'] = i;
   }
   return [n, nxt = std::move(nxt)](const string &t) -> bool {
      int pos = 0;
      for (char c : t) {
         int p = nxt[pos][c - 'a'];
         if (p >= n) {
            return false;
         }
         pos = p + 1;
      }
      return true;
   };
}
$0
// ==== test ====
void solve() {
   auto isSub = newSubseq("abcabd");
   assert(isSub("") && isSub("abd") && isSub("aab") && isSub("cbd") && isSub("abcabd"));
   assert(!isSub("dd") && !isSub("abcabda") && !isSub("e"));

   return;
}
