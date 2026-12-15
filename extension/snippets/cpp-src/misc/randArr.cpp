// prefix: randArr
// description: 生成一个长度为 n 的随机数组，每个数在 [lo, hi] 之间。拿来造数据，和暴力解法对拍很好用。用法：auto a = randArr(10, 1, 100);
// scope: global
// ==== snippet ====
vector<int64> randArr(int n, int64 lo, int64 hi) {
   static mt19937_64 rng(uint64(chrono::steady_clock::now().time_since_epoch().count()));
   uniform_int_distribution<int64> dist(lo, hi);
   vector<int64> a(n, 0);
   for (auto &x : a) {
      x = dist(rng);
   }
   return a;
}
$0
// ==== test ====
void solve() {
   auto a = randArr(1000, 1, 6);
   assert(int(a.size()) == 1000);
   assert(ranges::min(a) >= 1 && ranges::max(a) <= 6);
   assert(ranges::min(a) != ranges::max(a));

   return;
}
