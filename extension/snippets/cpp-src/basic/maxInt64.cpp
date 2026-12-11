// prefix: maxInt64
// description: int64 能装下的最大值，常拿来当「正无穷」用。注意再加一个数就溢出了。
// scope: local
// ==== snippet ====
numeric_limits<int64>::max()$0
// ==== test ====
void solve() {
   int64 x =
      SNIPPET
   ;
   assert(x == LLONG_MAX);

   return;
}
