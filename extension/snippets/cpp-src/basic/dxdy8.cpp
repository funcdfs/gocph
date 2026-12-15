// prefix: dxdy8
// description: 八个方向的偏移量 dx、dy，连斜着走都算上了：for (int d = 0; d < 8; d++) { int nx = x + dx[d], ny = y + dy[d]; }
// scope: local
// ==== snippet ====
array<int, 8> dx = {0, 1, 1, 1, 0, -1, -1, -1};
array<int, 8> dy = {1, 1, 0, -1, -1, -1, 0, 1};
$0
// ==== test ====
void solve() {
   SNIPPET
   set<pair<int, int>> st;
   for (int d = 0; d < 8; d++) {
      st.insert({dx[d], dy[d]});
   }
   assert(int(st.size()) == 8 && !st.contains({0, 0}));

   return;
}
