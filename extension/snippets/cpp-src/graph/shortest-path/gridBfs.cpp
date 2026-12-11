// prefix: gridBfs
// description: 网格图 BFS：grid 是地图，# 是墙，从 starts 里的所有格子同时出发，算出到每个格子最少走几步（上下左右）。用法：auto dist = gridBfs(grid, {{0, 0}}); 走不到的是 -1
// scope: global
// ==== snippet ====
// 多源网格 BFS：dist[i][j] 是最少步数，墙和走不到的格子是 -1
vector<vector<int>> gridBfs(const vector<string> &grid, const vector<pair<int, int>> &starts) {
   int n = int(grid.size()), m = int(grid[0].size());
   vector<vector<int>> dist(n, vector<int>(m, -1));
   queue<pair<int, int>> q;
   for (auto [x, y] : starts) {
      dist[x][y] = 0;
      q.push({x, y});
   }
   const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
   while (!q.empty()) {
      auto [x, y] = q.front();
      q.pop();
      for (int d = 0; d < 4; d++) {
         int nx = x + dx[d], ny = y + dy[d];
         if (nx >= 0 && nx < n && ny >= 0 && ny < m && grid[nx][ny] != '#' && dist[nx][ny] == -1) {
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
         }
      }
   }
   return dist;
}
$0
// ==== test ====
void solve() {
   vector<string> grid = {
      "..#.",
      ".##.",
      "....",
      "#..#",
   };
   auto dist = gridBfs(grid, {{0, 0}});
   assert(dist[0][1] == 1 && dist[2][0] == 2 && dist[0][3] == 7 && dist[3][2] == 5);
   assert(dist[0][2] == -1 && dist[3][0] == -1);
   auto two = gridBfs(grid, {{0, 0}, {0, 3}});
   assert(two[2][3] == 2 && two[2][1] == 3 && two[3][2] == 4);

   return;
}
