// prefix: sosDP
// description: 子集和 DP（高维前缀和）：原地修改 f，改完以后 f[mask] 等于 mask 的所有子集 sub 的 f[sub] 之和，O(2^bits * bits)。用法：sosDP(f, bits); f.size() 要是 1 << bits
// scope: local
// ==== snippet ====
// 想求「超集和」就把条件改成 !(mask >> i & 1)，并把 mask ^ (1 << i) 换成 mask | (1 << i)
auto sosDP = [](vector<int64> &f, int bits) -> void {
   for (int i = 0; i < bits; i++) {
      for (int mask = 0; mask < (1 << bits); mask++) {
         if (mask >> i & 1) {
            f[mask] += f[mask ^ (1 << i)];
         }
      }
   }

   return;
};$0
// ==== test ====
void solve() {
   SNIPPET
   int bits = 4;
   vector<int64> a(1 << bits, 0);
   for (int i = 0; i < (1 << bits); i++) {
      a[i] = i * 7 % 5 + 1;
   }
   vector<int64> f = a;
   sosDP(f, bits);
   for (int mask = 0; mask < (1 << bits); mask++) {
      int64 want = 0;
      for (int sub = 0; sub < (1 << bits); sub++) {
         if ((sub & mask) == sub) {
            want += a[sub];
         }
      }
      assert(f[mask] == want);
   }

   return;
}
