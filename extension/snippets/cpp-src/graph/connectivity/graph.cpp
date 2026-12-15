// prefix: graph
// description: 读入一张无向图存成邻接表：先读点数 n、边数 m，再读 m 条边（输入编号从 1 开始，存进 g 时转成从 0 开始）。
// scope: local
// ==== snippet ====
int ${1:n} = 0, ${2:m} = 0;
cin >> ${1:n} >> ${2:m};
vector<vector<int>> ${3:g}(${1:n});
for (int i = 0; i < ${2:m}; i++) {
   int u = 0, v = 0;
   cin >> u >> v;
   u--, v--;
   ${3:g}[u].push_back(v);
   ${3:g}[v].push_back(u);
}
$0
// ==== test ====
void solve() {
   istringstream in("4 3\n1 2\n2 3\n1 4\n");
   auto old = cin.rdbuf(in.rdbuf());
   SNIPPET
   cin.rdbuf(old);
   assert(n == 4 && m == 3);
   assert((g[0] == vector<int>{1, 3}));
   assert((g[1] == vector<int>{0, 2}));
   assert((g[2] == vector<int>{1}) && (g[3] == vector<int>{0}));

   return;
}
