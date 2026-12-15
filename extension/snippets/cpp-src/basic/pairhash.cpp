// prefix: pairhash
// description: 让 pair 能当 unordered_map / unordered_set 的键（标准库默认不支持）。用法：unordered_map<pair<int, int>, int, PairHash> mp;
// scope: global
// ==== snippet ====
struct PairHash {   // unordered_map<pair<int, int>, int, PairHash> mp;
   static uint64 mix(uint64 x) {   // splitmix64，打散哈希值
      x += 0x9e3779b97f4a7c15ULL;
      x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
      x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
      return x ^ (x >> 31);
   }
   template <class T1, class T2> size_t operator()(const pair<T1, T2> &p) const {
      uint64 h1 = hash<T1>{}(p.first);
      uint64 h2 = hash<T2>{}(p.second);
      return size_t(mix(h1 * 31 + mix(h2)));
   }
};
$0
// ==== test ====
void solve() {
   unordered_map<pair<int, int>, int, PairHash> mp;
   mp[{1, 2}] = 3;
   mp[{2, 1}] = 4;
   assert((mp[{1, 2}] == 3 && mp[{2, 1}] == 4 && int(mp.size()) == 2));
   assert(PairHash{}(pair{1, 2}) != PairHash{}(pair{2, 1}));
   unordered_set<pair<int64, int>, PairHash> st = {{1, 1}, {1, 1}};
   assert(int(st.size()) == 1);

   return;
}
