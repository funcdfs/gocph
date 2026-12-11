// prefix: seti
// description: 声明一个 int 集合 set<int>（自动去重、从小到大）。用法：st.insert(x); st.contains(x); st.erase(x)
// scope: local
// ==== snippet ====
set<int> ${1:st};$0
// ==== test ====
void solve() {
   SNIPPET
   st.insert(3);
   st.insert(1);
   st.insert(3);
   assert(int(st.size()) == 2 && *st.begin() == 1 && st.contains(3));

   return;
}
