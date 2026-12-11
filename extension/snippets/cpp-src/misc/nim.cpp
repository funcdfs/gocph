// prefix: nim
// description: Nim 游戏：有几堆石子，两人轮流从任意一堆里拿走任意多颗，拿到最后一颗的人赢。用法：nim(piles) 返回先手是不是必胜
// scope: global
// ==== snippet ====
template <class T> bool nim(const vector<T> &piles) {
   T x = 0;
   for (const T &p : piles) {
      x ^= p;
   }
   return x != 0;   // 全部异或起来不是 0，先手就赢定了
}
$0
// ==== test ====
void solve() {
   assert(nim(vector<int>{1, 2, 3}) == false);
   assert(nim(vector<int64>{1, 2, 4}) == true);

   return;
}
