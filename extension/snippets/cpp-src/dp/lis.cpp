// prefix: lis
// description: 最长上升子序列：挑出尽量多的数，位置从左到右、数值严格变大，返回长度，O(n log n)。用法：int len = lis(a); 想要「不下降」就把 lower_bound 换成 upper_bound
// scope: local
// ==== snippet ====
auto lis = [](const vector<int64> &a) -> int {
   vector<int64> tail;   // tail[k]：长度为 k + 1 的上升子序列的最小结尾
   for (int64 v : a) {
      auto it = lower_bound(tail.begin(), tail.end(), v);
      if (it == tail.end()) {
         tail.push_back(v);
      } else {
         *it = v;
      }
   }
   return int(tail.size());
};$0
// ==== test ====
void solve() {
   SNIPPET
   assert(lis({10, 9, 2, 5, 3, 7, 101, 18}) == 4);
   assert(lis({0, 1, 0, 3, 2, 3}) == 4);
   assert(lis({7, 7, 7, 7}) == 1);
   assert(lis({}) == 0);

   return;
}
