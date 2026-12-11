// prefix: sum
// description: 把数组加起来得到总和，用 int64 存，不怕溢出。
// scope: local
// ==== snippet ====
int64 ${1:sum} = accumulate(${2:a}.begin(), ${2:a}.end(), 0LL);$0
// ==== test ====
void solve() {
   vector<int> a = {2000000000, 2000000000, 1};
   SNIPPET
   assert(sum == 4000000001LL);

   return;
}
