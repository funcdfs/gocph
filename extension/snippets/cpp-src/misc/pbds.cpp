// prefix: pbds
// description: 平衡树（只有 g++ 能用，基于 __gnu_pbds）：比 set 多了「查第 k 小」和「查排名」。用法：TreeSet<int> st; st.insert(x); *st.find_by_order(k) 是第 k 小（从 0 数）; st.order_of_key(x) 是比 x 小的个数
// scope: global
// requires: gcc
// ==== snippet ====
#pragma push_macro("endl")   // 模板把 endl 定义成了宏，调试模式下 pb_ds 内部要用 std::endl，先临时撤掉
#undef endl
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#pragma pop_macro("endl")

template <class T> using TreeSet = __gnu_pbds::tree<T, __gnu_pbds::null_type, less<T>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;
template <class K, class V> using TreeMap = __gnu_pbds::tree<K, V, less<K>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;
/*
   TreeSet<int> st;  st.insert(x); st.erase(x);
   第 k 小（从 0 数）：*st.find_by_order(k)     比 x 小的个数：st.order_of_key(x)
   前驱（< x 的最大值）：*prev(st.lower_bound(x))   后继（> x 的最小值）：*st.upper_bound(x)
   要存重复值（多重集合）：TreeSet<pair<int, int>>，第二维放一个不重复的编号，比如插入顺序
   TreeMap<int, int> mp;  mp[k] = v;  mp.find_by_order(k)->second
*/
$0
// ==== test ====
void solve() {
   TreeSet<int> st;
   for (int x : {5, 1, 9, 3, 5}) {
      st.insert(x);
   }
   assert(int(st.size()) == 4);
   assert(*st.find_by_order(0) == 1 && *st.find_by_order(2) == 5);
   assert(int(st.order_of_key(5)) == 2 && int(st.order_of_key(4)) == 2);
   assert(*prev(st.lower_bound(5)) == 3 && *st.upper_bound(5) == 9);
   st.erase(5);
   assert(*st.find_by_order(2) == 9);

   TreeSet<pair<int, int>> ms;   // 多重集合
   int id = 0;
   for (int x : {2, 2, 1}) {
      ms.insert({x, id++});
   }
   assert(int(ms.order_of_key({2, 0})) == 1 && int(ms.size()) == 3);

   TreeMap<int, int> mp;
   mp[10] = 1;
   mp[5] = 2;
   assert(mp.find_by_order(0)->second == 2 && int(mp.order_of_key(10)) == 1);

   return;
}
