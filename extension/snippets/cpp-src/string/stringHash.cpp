// prefix: stringHash
// description: 字符串哈希（双模数 + 随机底数）：把每段子串变成一个数，比较两段是否相同只要比数字，O(1)。用法：StringHash h(s); h.get(l, r) 是子串 s[l, r) 的哈希；不同字符串之间也能比
// scope: global
// ==== snippet ====
// 字符串哈希：get(l, r) 返回 s[l, r) 的哈希对，两段相同 <=> 哈希相同（极小概率冲突）
struct StringHash {
   static constexpr int64 M1 = 1'000'000'007, M2 = 1'000'000'009;
   vector<int64> h1, h2, p1, p2;

   static pair<int64, int64> bases() {   // 随机底数，所有实例共用
      static const pair<int64, int64> b = [] {
         mt19937_64 rng(uint64(chrono::steady_clock::now().time_since_epoch().count()));
         return pair<int64, int64>{int64(rng() % 900'000'000) + 1000, int64(rng() % 900'000'000) + 1000};
      }();
      return b;
   }
   StringHash(const string &s) {
      auto [b1, b2] = bases();
      int n = int(s.size());
      h1.assign(n + 1, 0);
      h2.assign(n + 1, 0);
      p1.assign(n + 1, 1);
      p2.assign(n + 1, 1);
      for (int i = 0; i < n; i++) {
         int64 c = int64((unsigned char)s[i]);
         h1[i + 1] = (h1[i] * b1 + c) % M1;
         h2[i + 1] = (h2[i] * b2 + c) % M2;
         p1[i + 1] = p1[i] * b1 % M1;
         p2[i + 1] = p2[i] * b2 % M2;
      }
   }
   pair<int64, int64> get(int l, int r) const {   // 子串 [l, r)
      int64 a = ((h1[r] - h1[l] * p1[r - l]) % M1 + M1) % M1;
      int64 b = ((h2[r] - h2[l] * p2[r - l]) % M2 + M2) % M2;
      return {a, b};
   }
};
$0
// ==== test ====
void solve() {
   string s = "abracadabra";
   StringHash h(s);
   int n = int(s.size());
   for (int l1 = 0; l1 < n; l1++) {
      for (int r1 = l1; r1 <= n; r1++) {
         for (int l2 = 0; l2 + (r1 - l1) <= n; l2++) {
            int r2 = l2 + (r1 - l1);
            bool same = s.substr(size_t(l1), size_t(r1 - l1)) == s.substr(size_t(l2), size_t(r2 - l2));
            assert(same == (h.get(l1, r1) == h.get(l2, r2)));
         }
      }
   }
   StringHash t("xxabra");
   assert(t.get(2, 6) == h.get(7, 11) && t.get(2, 6) == h.get(0, 4));

   return;
}
