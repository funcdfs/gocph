// prefix: grid4
// description: 挨个走访格子 (x, y) 的上下左右邻居 (nx, ny)，出了 n 行 m 列地图的会自动跳过。
// scope: local
// ==== snippet ====
for (auto [di, dj] : {pair{-1, 0}, pair{1, 0}, pair{0, -1}, pair{0, 1}}) {
   int nx = ${1:x} + di, ny = ${2:y} + dj;
   if (nx < 0 || nx >= ${3:n} || ny < 0 || ny >= ${4:m}) {
      continue;
   }
   $0
}
// ==== test ====
void solve() {
   int n = 3, m = 3, x = 0, y = 0;
   SNIPPET
   int cnt = 0;
   for (auto [di, dj] : {pair{-1, 0}, pair{1, 0}, pair{0, -1}, pair{0, 1}}) {
      int nx = x + di, ny = y + dj;
      if (nx < 0 || nx >= n || ny < 0 || ny >= m) {
         continue;
      }
      cnt++;
   }
   assert(cnt == 2);

   return;
}
