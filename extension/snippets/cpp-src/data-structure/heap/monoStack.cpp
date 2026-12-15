// prefix: monoStack
// description: 单调栈：对每个位置，找出左边和右边第一个比它小的元素的下标（没有时是 -1 和 n）。用法：auto [L, R] = monoStack(a); 求「每段区间最小值之和」这类题的好帮手
// scope: local
// ==== snippet ====
// 想找「比它大」就把 >= 改成 <=
auto monoStack = [](const vector<int64> &a) -> pair<vector<int>, vector<int>> {
   int n = int(a.size());
   vector<int> L(n, -1), R(n, n), st;
   for (int i = 0; i < n; i++) {
      while (!st.empty() && a[st.back()] >= a[i]) {
         st.pop_back();
      }
      if (!st.empty()) {
         L[i] = st.back();
      }
      st.push_back(i);
   }
   st.clear();
   for (int i = n - 1; i >= 0; i--) {
      while (!st.empty() && a[st.back()] >= a[i]) {
         st.pop_back();
      }
      if (!st.empty()) {
         R[i] = st.back();
      }
      st.push_back(i);
   }
   return {L, R};
};$0
// ==== test ====
void solve() {
   SNIPPET
   vector<int64> a = {3, 1, 4, 1, 5, 9, 2, 6};
   int n = int(a.size());
   auto [L, R] = monoStack(a);
   for (int i = 0; i < n; i++) {
      int l = i - 1;
      while (l >= 0 && a[l] >= a[i]) {
         l--;
      }
      int r = i + 1;
      while (r < n && a[r] >= a[i]) {
         r++;
      }
      assert(L[i] == l && R[i] == r);
   }

   return;
}
