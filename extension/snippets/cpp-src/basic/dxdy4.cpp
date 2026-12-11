// prefix: dxdy4
// description: 上下左右四个方向的偏移量 dx、dy，在地图上走路时用：for (int d = 0; d < 4; d++) { int nx = x + dx[d], ny = y + dy[d]; }
// scope: local
// ==== snippet ====
array<int, 4> dx = {-1, 1, 0, 0};
array<int, 4> dy = {0, 0, -1, 1};
$0
// ==== test ====
void solve() {
   SNIPPET
   int sx = 0, sy = 0;
   for (int d = 0; d < 4; d++) {
      sx += dx[d];
      sy += abs(dy[d]);
   }
   assert(sx == 0 && sy == 2);

   return;
}
