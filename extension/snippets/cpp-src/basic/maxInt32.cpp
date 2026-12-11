// prefix: maxInt32
// description: int（int32）能装下的最大值 2147483647。
// scope: local
// ==== snippet ====
numeric_limits<int32>::max()$0
// ==== test ====
void solve() {
   int x =
      SNIPPET
   ;
   assert(x == 2147483647);

   return;
}
