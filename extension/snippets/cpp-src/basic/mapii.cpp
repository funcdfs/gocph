// prefix: mapii
// description: 声明一个 map<int, int>（有序，键从小到大），计数、映射时用。用法：mp[x]++; mp.contains(x)
// scope: local
// ==== snippet ====
map<int, int> ${1:mp};$0
// ==== test ====
void solve() {
   SNIPPET
   mp[3]++;
   mp[1] += 2;
   assert(mp.begin()->first == 1 && mp[3] == 1 && !mp.contains(2));

   return;
}
