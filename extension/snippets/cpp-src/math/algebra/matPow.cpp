// prefix: matPow
// description: 矩阵快速幂（取模）：把方阵 a 自乘 k 次，O(n³ log k)。线性递推的第 n 项太大循环不动时用。用法：Mat r = matPow(a, k, mod); 也可单独 matMul(a, b, mod)
// scope: global
// ==== snippet ====
using Mat = vector<vector<int64>>;
Mat matMul(const Mat &a, const Mat &b, int64 mod) {
   int n = int(a.size()), m = int(b[0].size()), K = int(b.size());
   Mat c(n, vector<int64>(m, 0));
   for (int i = 0; i < n; i++) {
      for (int p = 0; p < K; p++) {
         if (a[i][p] == 0) {
            continue;
         }
         for (int j = 0; j < m; j++) {
            c[i][j] = (c[i][j] + a[i][p] * b[p][j]) % mod;
         }
      }
   }
   return c;
}
Mat matPow(Mat a, int64 k, int64 mod) {
   int n = int(a.size());
   Mat res(n, vector<int64>(n, 0));
   for (int i = 0; i < n; i++) {
      res[i][i] = 1 % mod;   // 单位矩阵
   }
   for (; k > 0; k >>= 1) {
      if (k & 1) {
         res = matMul(res, a, mod);
      }
      a = matMul(a, a, mod);
   }
   return res;
}
$0
// ==== test ====
void solve() {
   int64 mod = 1000000007;
   vector<int64> fib(200, 0);
   fib[1] = 1;
   for (int i = 2; i < 200; i++) {
      fib[i] = (fib[i - 1] + fib[i - 2]) % mod;
   }
   Mat a = {{1, 1}, {1, 0}};   // [F(n+1), F(n)] = a^n * [1, 0]
   for (int n = 0; n + 1 < 200; n++) {
      Mat r = matPow(a, n, mod);
      assert(r[0][1] == fib[n] && r[0][0] == fib[n + 1]);
   }
   Mat b = {{1, 2, 3}, {4, 5, 6}}, c = {{1}, {0}, {1}};
   assert((matMul(b, c, mod) == Mat{{4}, {10}}));
   assert((matPow(a, 5, 1) == Mat{{0, 0}, {0, 0}}));

   return;
}
