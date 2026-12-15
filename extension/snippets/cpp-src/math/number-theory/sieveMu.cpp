// prefix: sieveMu
// description: 莫比乌斯函数表（线性筛）：x 含平方因子时 mu = 0，否则质因子个数为偶数 mu = 1、奇数 mu = -1，mu[1] = 1。做容斥、莫比乌斯反演用。用法：auto mu = sieveMu(n);
// scope: global
// ==== snippet ====
vector<int> sieveMu(int n) {
   vector<int> mu(n + 1, 0), primes;
   vector<bool> composite(n + 1, false);
   if (n >= 1) {
      mu[1] = 1;
   }
   for (int i = 2; i <= n; i++) {
      if (!composite[i]) {
         primes.push_back(i);
         mu[i] = -1;
      }
      for (int p : primes) {
         if (int64(i) * p > n) {
            break;
         }
         composite[i * p] = true;
         if (i % p == 0) {   // i * p 含质数的平方
            mu[i * p] = 0;
            break;
         }
         mu[i * p] = -mu[i];
      }
   }
   return mu;
}
$0
// ==== test ====
void solve() {
   int n = 500;
   auto mu = sieveMu(n);
   for (int x = 1; x <= n; x++) {
      int y = x, cnt = 0, want = 0;
      bool square = false;
      for (int d = 2; d * d <= y; d++) {
         if (y % d == 0) {
            y /= d;
            cnt++;
            if (y % d == 0) {
               square = true;
            }
            while (y % d == 0) {
               y /= d;
            }
         }
      }
      if (y > 1) {
         cnt++;
      }
      want = square ? 0 : (cnt % 2 == 0 ? 1 : -1);
      assert(mu[x] == want);
   }

   return;
}
