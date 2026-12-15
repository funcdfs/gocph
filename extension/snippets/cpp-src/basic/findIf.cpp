// prefix: findIf
// description: 找第一个满足条件的元素，得到迭代器；找不到时等于 a.end()。下标是 it - a.begin()
// scope: local
// ==== snippet ====
auto ${1:it} = find_if(${2:a}.begin(), ${2:a}.end(), [&](const auto &e) -> bool { return ${3:e > 0}; });$0
// ==== test ====
void solve() {
   vector<int> a = {-1, 2, 0, 5};
   SNIPPET
   assert(it != a.end() && *it == 2 && it - a.begin() == 1);

   return;
}
