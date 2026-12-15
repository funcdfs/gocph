// prefix: sieve
// description: 线性筛：一次算出 n 以内所有质数，顺便记下每个数的最小质因子 lpf（可以 O(log) 分解质因数）。用法：sieve(n); primes; lpf[x]
// scope: global
// ==== snippet ====
vector<int> primes;   // n 以内的质数，从小到大
vector<int> lpf;      // lpf[x]：x 的最小质因子，lpf[0] = lpf[1] = 0
void sieve(int n) {
   lpf.assign(n + 1, 0);
   primes.clear();
   for (int i = 2; i <= n; i++) {
      if (lpf[i] == 0) {
         lpf[i] = i;
         primes.push_back(i);
      }
      for (int p : primes) {
         if (p > lpf[i] || int64(i) * p > n) {
            break;
         }
         lpf[i * p] = p;
      }
   }

   return;
}
$0
// ==== test ====
void solve() {
   int n = 1000;
   sieve(n);
   vector<int> want;
   for (int x = 2; x <= n; x++) {
      int d = 2;
      while (d * d <= x && x % d != 0) {
         d++;
      }
      int least = d * d <= x ? d : x;
      assert(lpf[x] == least);
      if (least == x) {
         want.push_back(x);
      }
   }
   assert(primes == want);

   return;
}
