// prefix: maxSubarray
// description: 最大子段和：数组里连续的一段（不能为空），加起来最大是多少；全是负数时就是最大的那个数。用法：int64 best = maxSubarray(a);
// scope: local
// ==== snippet ====
auto maxSubarray = [](const vector<int64> &a) -> int64 {
   int64 cur = a[0], best = a[0];
   for (int i = 1; i < int(a.size()); i++) {
      cur = max(cur + a[i], a[i]);   // 要么接着前面的，要么从自己重新开始
      best = max(best, cur);
   }
   return best;
};$0
// ==== test ====
void solve() {
   SNIPPET
   assert(maxSubarray({-2, 1, -3, 4, -1, 2, 1, -5, 4}) == 6);
   assert(maxSubarray({-3, -1, -2}) == -1);
   assert(maxSubarray({5}) == 5);

   return;
}
