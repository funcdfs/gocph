// prefix: countIf
// description: 数一数数组里有几个元素满足条件。用法：把 e > 0 换成你的条件，e 是当前元素
// scope: local
// ==== snippet ====
int ${1:cnt} = int(count_if(${2:a}.begin(), ${2:a}.end(), [&](const auto &e) -> bool { return ${3:e > 0}; }));$0
// ==== test ====
void solve() {
   vector<int> a = {-1, 2, 0, 5};
   SNIPPET
   assert(cnt == 2);

   return;
}
