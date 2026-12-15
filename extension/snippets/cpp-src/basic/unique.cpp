// prefix: unique
// description: 排序并去重，相同的值只留一个，数组会变短。用法：处理完 a 里是从小到大、互不相同的值
// scope: local
// ==== snippet ====
sort(${1:a}.begin(), ${1:a}.end());
${1:a}.erase(unique(${1:a}.begin(), ${1:a}.end()), ${1:a}.end());$0
// ==== test ====
void solve() {
   vector<int> a = {3, 1, 3, 2, 1};
   SNIPPET
   assert((a == vector<int>{1, 2, 3}));

   return;
}
