// prefix: ii
// description: 给 pair<int, int> 起个小名 ii，存坐标、区间、(值, 下标) 时少敲字。用法：vector<ii> a; a.emplace_back(x, y); auto [l, r] = a[0];
// scope: global
// ==== snippet ====
using ii = pair<int, int>;$0
// ==== test ====
void solve() {
   vector<ii> a = {{3, 1}, {1, 2}};
   sort(a.begin(), a.end());
   auto [l, r] = a[0];
   assert(l == 1 && r == 2);

   return;
}
