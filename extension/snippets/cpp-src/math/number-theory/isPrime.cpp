// prefix: isPrime
// description: 试除法判断一个数是不是质数，O(√x)。只判断几次时用它；要判断很多次用 sieve，数很大用 millerRabin。用法：isPrime(x)
// scope: global
// ==== snippet ====
bool isPrime(int64 x) {
   if (x < 2) {
      return false;
   }
   for (int64 i = 2; i * i <= x; i++) {
      if (x % i == 0) {
         return false;
      }
   }
   return true;
}
$0
// ==== test ====
void solve() {
   vector<int> small = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
   for (int x = -3; x < 30; x++) {
      bool want = find(small.begin(), small.end(), x) != small.end();
      assert(isPrime(x) == want);
   }
   assert(isPrime(1000000007) && !isPrime(1000000007LL * 3));

   return;
}
