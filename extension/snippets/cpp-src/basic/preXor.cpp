// prefix: preXor
// description: 前缀异或：预处理一次，之后任何一段的异或都能一步算出来。s[r] ^ s[l] 是 a[l..r-1] 的异或（左闭右开）。
// scope: local
// ==== snippet ====
vector<int64> ${1:s}(${2:a}.size() + 1, 0);   // s[r] ^ s[l] 是 [l, r) 的异或
for (int i = 0; i < int(${2:a}.size()); i++) {
   ${1:s}[i + 1] = ${1:s}[i] ^ ${2:a}[i];
}
$0
// ==== test ====
void solve() {
   vector<int> a = {1, 2, 3, 4};
   SNIPPET
   assert(s[3] == 0 && (s[4] ^ s[2]) == 7);

   return;
}
