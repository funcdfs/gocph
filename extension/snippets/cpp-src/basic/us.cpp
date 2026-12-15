// prefix: us
// description: 声明一个哈希集合 unordered_set，判断在不在平均 O(1)，但不排序。用法：st.insert(x); st.contains(x)
// scope: local
// ==== snippet ====
unordered_set<${1:int}> ${2:st};$0
// ==== test ====
void solve() {
   SNIPPET
   st.insert(7);
   st.insert(7);
   assert(int(st.size()) == 1 && st.contains(7));

   return;
}
