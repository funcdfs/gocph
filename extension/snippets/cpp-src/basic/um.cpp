// prefix: um
// description: 声明一个哈希表 unordered_map，查找平均 O(1)，但不按键排序。用法：mp[key]++; mp.contains(key)
// scope: local
// ==== snippet ====
unordered_map<${1:int}, ${2:int}> ${3:mp};$0
// ==== test ====
void solve() {
   SNIPPET
   mp[5]++;
   mp[5]++;
   assert(mp[5] == 2 && !mp.contains(4));

   return;
}
