// prefix: trie
// description: 字典树：把一堆小写单词挂成一棵树，查完整单词出现几次、有几个单词以某个前缀开头都很快。用法：Trie t; t.insert(s); t.count(s) 是 s 出现的次数; t.prefix(p) 是以 p 开头的单词数
// scope: global
// ==== snippet ====
struct Trie {
   vector<array<int, 26>> nxt;   // nxt[u][c]：u 往下走字母 c 到哪个节点，0 表示没有
   vector<int> pass, cnt;        // 经过 u 的单词数、在 u 结束的单词数

   Trie() { newNode(); }   // Trie t; 0 号点是根
   int newNode() {
      nxt.push_back({});
      pass.push_back(0);
      cnt.push_back(0);
      return int(nxt.size()) - 1;
   }
   void insert(const string &s) {
      int u = 0;
      pass[u]++;
      for (char ch : s) {
         int c = ch - 'a';
         if (!nxt[u][c]) {
            int v = newNode();   // 先建点再赋值，push_back 可能让引用失效
            nxt[u][c] = v;
         }
         u = nxt[u][c];
         pass[u]++;
      }
      cnt[u]++;

      return;
   }
   int find(const string &s) {   // 走到 s 对应的节点，走不通返回 -1
      int u = 0;
      for (char ch : s) {
         u = nxt[u][ch - 'a'];
         if (!u) {
            return -1;
         }
      }
      return u;
   }
   int count(const string &s) {
      int u = find(s);
      return u < 0 ? 0 : cnt[u];
   }
   int prefix(const string &p) {
      int u = find(p);
      return u < 0 ? 0 : pass[u];
   }
};
$0
// ==== test ====
void solve() {
   Trie t;
   for (string s : {"apple", "app", "apple", "banana", "band"}) {
      t.insert(s);
   }
   assert(t.count("apple") == 2 && t.count("app") == 1 && t.count("ap") == 0 && t.count("cat") == 0);
   assert(t.prefix("app") == 3 && t.prefix("ban") == 2 && t.prefix("") == 5 && t.prefix("bx") == 0);

   return;
}
