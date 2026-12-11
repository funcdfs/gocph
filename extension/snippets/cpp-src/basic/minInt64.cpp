// prefix: minInt64
// description: int64 能装下的最小值，常拿来当「负无穷」用。注意再减一个数就溢出了。
// scope: local
// ==== snippet ====
numeric_limits<int64>::min()$0
// ==== test ====
void solve() {
   int64 x =
      SNIPPET
   ;
   assert(x == LLONG_MIN);

   return;
}
