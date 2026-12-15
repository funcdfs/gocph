// prefix: grundy
// description: SG 函数：grundy(n, nxt) 算出 0 到 n 每个状态的 SG 值，nxt(x) 列出从状态 x 走一步能到的状态（都要比 x 小）。SG 值是 0 的状态，轮到谁谁就输；多个游戏合起来看 SG 值的异或。
// scope: global
// ==== snippet ====
vector<int> grundy(int n, const function<vector<int>(int)> &nxt) {
   vector<int> sg(n + 1, 0);
   for (int x = 0; x <= n; x++) {
      vector<int> to = nxt(x);
      vector<bool> seen(to.size() + 1, false);   // SG 值 = 后继状态 SG 值里没出现过的最小非负整数
      for (int y : to) {
         if (sg[y] < int(seen.size())) {
            seen[sg[y]] = true;
         }
      }
      while (seen[sg[x]]) {
         sg[x]++;
      }
   }
   return sg;
}
$0
// ==== test ====
void solve() {
   // 每次拿 1~3 颗：SG(x) = x % 4
   auto sg = grundy(10, [](int x) -> vector<int> {
      vector<int> res;
      for (int k = 1; k <= 3 && k <= x; k++) {
         res.push_back(x - k);
      }
      return res;
   });
   for (int x = 0; x <= 10; x++) {
      assert(sg[x] == x % 4);
   }

   return;
}
