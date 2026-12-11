// prefix: shuffle
// description: 把数组随机打乱（用当前时间当种子，每次运行都不一样）。担心有人专门造数据卡你（比如卡快排、卡哈希）的时候，打乱一下往往就没事了。
// scope: local
// ==== snippet ====
shuffle(${1:a}.begin(), ${1:a}.end(), mt19937_64(uint64(chrono::steady_clock::now().time_since_epoch().count())));$0
// ==== test ====
void solve() {
   vector<int> a(100, 0);
   iota(a.begin(), a.end(), 0);
   auto b = a;
   SNIPPET
   assert(a != b);
   sort(a.begin(), a.end());
   assert(a == b);

   return;
}
