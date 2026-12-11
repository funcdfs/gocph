// prefix: ingrid
// description: 读 n 行字符串，比如一张地图。用法：grid[i][j] 是第 i 行第 j 个字符
// scope: local
// ==== snippet ====
vector<string> ${1:grid}(${2:n});
cin >> ${1:grid};$0
// ==== test ====
void solve() {
   int n = 2;
   istringstream iss("#.\n.#");
   auto *old = cin.rdbuf(iss.rdbuf());
   SNIPPET
   cin.rdbuf(old);
   assert(grid[0] == "#." && grid[1][1] == '#');

   return;
}
