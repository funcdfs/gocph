// prefix: acam
// description: AC 自动机：拿着很多个模式串，一次扫描就在文本里把它们全找出来。只支持小写字母。用法：Acam ac(patterns); auto cnt = ac.query(text); cnt[i] 是 patterns[i] 在 text 里出现的次数（可重叠）
// scope: global
// ==== snippet ====
// AC 自动机：trie + fail 指针，转移补全成图；query 时在 fail 树上把次数往上累加
struct Acam {
   vector<array<int, 26>> tr;
   vector<int> fail, order, endAt;   // order：BFS 顺序；endAt[i]：第 i 个模式串结尾的节点

   Acam(const vector<string> &pats) {
      tr.push_back({});
      for (auto &p : pats) {
         int u = 0;
         for (char c : p) {
            int x = c - 'a';
            if (!tr[u][x]) {
               tr[u][x] = int(tr.size());
               tr.push_back({});
            }
            u = tr[u][x];
         }
         endAt.push_back(u);
      }
      fail.assign(tr.size(), 0);
      queue<int> q;
      for (int x = 0; x < 26; x++) {
         if (tr[0][x]) {
            q.push(tr[0][x]);
         }
      }
      while (!q.empty()) {
         int u = q.front();
         q.pop();
         order.push_back(u);
         for (int x = 0; x < 26; x++) {
            int v = tr[u][x];
            if (v) {
               fail[v] = tr[fail[u]][x];
               q.push(v);
            } else {
               tr[u][x] = tr[fail[u]][x];
            }
         }
      }
   }
   vector<int> query(const string &text) const {
      vector<int> cnt(tr.size(), 0);
      int u = 0;
      for (char c : text) {
         u = tr[u][c - 'a'];
         cnt[u]++;
      }
      for (int i = int(order.size()) - 1; i >= 0; i--) {   // 深的先加给 fail
         cnt[fail[order[i]]] += cnt[order[i]];
      }
      vector<int> res;
      for (int e : endAt) {
         res.push_back(cnt[e]);
      }
      return res;
   }
};
$0
// ==== test ====
void solve() {
   vector<string> pats = {"he", "she", "his", "hers", "e", "he"};
   Acam ac(pats);
   string text = "ushersheishis";
   auto cnt = ac.query(text);
   for (int i = 0; i < int(pats.size()); i++) {
      int want = 0;
      for (size_t p = text.find(pats[i]); p != string::npos; p = text.find(pats[i], p + 1)) {
         want++;
      }
      assert(cnt[i] == want);
   }
   assert(cnt[0] == 2 && cnt[1] == 2 && cnt[2] == 1 && cnt[3] == 1);

   return;
}
