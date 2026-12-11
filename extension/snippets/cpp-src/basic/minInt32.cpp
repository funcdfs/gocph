// prefix: minInt32
// description: int（int32）能装下的最小值 -2147483648。
// scope: local
// ==== snippet ====
numeric_limits<int32>::min()$0
// ==== test ====
void solve() {
   int x =
      SNIPPET
   ;
   assert(x == INT_MIN);

   return;
}
