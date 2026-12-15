// prefix: divisors
// description: 枚举一个数的所有约数，O(√x)，从小到大返回。用法：auto ds = divisors(x);
// scope: global
// ==== snippet ====
vector<int64> divisors(int64 x) {
   vector<int64> small, large;   // 约数成对出现，只枚举到平方根
   for (int64 d = 1; d * d <= x; d++) {
      if (x % d == 0) {
         small.push_back(d);
         if (d * d != x) {
            large.push_back(x / d);
         }
      }
   }
   small.insert(small.end(), large.rbegin(), large.rend());
   return small;
}
$0
// ==== test ====
void solve() {
   for (int64 x = 1; x <= 500; x++) {
      vector<int64> want;
      for (int64 d = 1; d <= x; d++) {
         if (x % d == 0) {
            want.push_back(d);
         }
      }
      assert(divisors(x) == want);
   }

   return;
}
