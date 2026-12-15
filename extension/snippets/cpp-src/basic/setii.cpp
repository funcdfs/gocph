// prefix: setii
// description: 声明一个 int64 集合 set<int64>，用法和 seti 一样：st.insert(x); st.contains(x)
// scope: local
// ==== snippet ====
set<int64> ${1:st};$0
// ==== test ====
void solve() {
   SNIPPET
   st.insert(int64(1e18));
   st.insert(1);
   assert(int(st.size()) == 2 && *st.rbegin() == int64(1e18));

   return;
}
