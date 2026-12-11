// prefix: trieXor
// description: 01 字典树：把一堆数按二进制挂成一棵树，快速求「x 和集合里某个数异或的最大值」，支持删除。用法：TrieXor t; t.insert(v); t.erase(v); t.maxXor(x)（集合不能为空）
// scope: global
// ==== snippet ====
struct TrieXor {
   static constexpr int B = 30;   // 数值位数，int64 改成 62
   vector<array<int, 2>> nxt;
   vector<int> cnt;               // 经过这个节点的数有几个

   TrieXor() { newNode(); }   // TrieXor t;
   int newNode() {
      nxt.push_back({0, 0});
      cnt.push_back(0);
      return int(nxt.size()) - 1;
   }
   void insert(int v, int d = 1) {   // d = -1 就是删除
      int u = 0;
      cnt[u] += d;
      for (int i = B - 1; i >= 0; i--) {
         int b = v >> i & 1;
         if (!nxt[u][b]) {
            int w = newNode();
            nxt[u][b] = w;
         }
         u = nxt[u][b];
         cnt[u] += d;
      }

      return;
   }
   void erase(int v) { insert(v, -1); }   // v 必须在集合里
   int maxXor(int x) {   // 集合不能为空
      int u = 0, res = 0;
      for (int i = B - 1; i >= 0; i--) {
         int b = x >> i & 1;
         int want = nxt[u][b ^ 1];
         if (want && cnt[want] > 0) {   // 能走相反的那一位就走
            res |= 1 << i;
            u = want;
         } else {
            u = nxt[u][b];
         }
      }
      return res;
   }
};
$0
// ==== test ====
void solve() {
   TrieXor t;
   multiset<int> s;
   for (int v : {3, 10, 5, 25, 2, 8}) {
      t.insert(v);
      s.insert(v);
   }
   auto brute = [&](int x) -> int {
      int res = 0;
      for (int v : s) {
         res = max(res, x ^ v);
      }
      return res;
   };
   for (int x = 0; x < 64; x++) {
      assert(t.maxXor(x) == brute(x));
   }
   t.erase(25);
   s.erase(s.find(25));
   for (int x = 0; x < 64; x++) {
      assert(t.maxXor(x) == brute(x));
   }

   return;
}
