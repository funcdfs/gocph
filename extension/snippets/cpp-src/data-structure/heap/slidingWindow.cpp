// prefix: slidingWindow
// description: 固定长度的滑动窗口最值：长度为 k 的窗口从左滑到右，返回每个窗口里的最大值。用法：slidingWindow(a, k, less<>()) 求最大值，传 greater<>() 求最小值
// scope: local
// ==== snippet ====
auto slidingWindow = [](const vector<int64> &a, int k, auto cmp) -> vector<int64> {
   int n = int(a.size());
   vector<int64> res;
   deque<int> q;   // 存下标，队头就是当前窗口的答案
   for (int i = 0; i < n; i++) {
      while (!q.empty() && !cmp(a[i], a[q.back()])) {
         q.pop_back();
      }
      q.push_back(i);
      if (i - q.front() >= k) {
         q.pop_front();
      }
      if (i >= k - 1) {
         res.push_back(a[q.front()]);
      }
   }
   return res;
};$0
// ==== test ====
void solve() {
   SNIPPET
   vector<int64> a = {1, 3, -1, -3, 5, 3, 6, 7};
   assert((slidingWindow(a, 3, less<>()) == vector<int64>{3, 3, 5, 5, 6, 7}));
   assert((slidingWindow(a, 3, greater<>()) == vector<int64>{-1, -3, -3, -3, 3, 3}));
   assert((slidingWindow(a, 1, less<>()) == a));

   return;
}
