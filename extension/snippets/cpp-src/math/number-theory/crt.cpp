// prefix: crt
// description: 中国剩余定理：把 x ≡ r1 (mod m1)、x ≡ r2 (mod m2) 合并成 x ≡ r (mod m)，模数不要求互质，无解返回 false；合并多条就反复调用。用法：int64 r = 0, m = 0; bool ok = crt(r1, m1, r2, m2, r, m);
// scope: global
// ==== snippet ====
bool crt(int64 r1, int64 m1, int64 r2, int64 m2, int64 &r, int64 &m) {
   r1 = (r1 % m1 + m1) % m1;   // 余数先归到 [0, m1)
   // 解 m1 * t ≡ r2 - r1 (mod m2)：扩展欧几里得求 m1 * p + m2 * q = g
   int64 a = m1, b = m2, p = 1, q = 0;
   while (b != 0) {
      int64 t = a / b;
      a -= t * b;
      swap(a, b);
      p -= t * q;
      swap(p, q);
   }
   int64 g = a;
   int64 diff = ((r2 - r1) % m2 + m2) % m2;
   if (diff % g != 0) {
      return false;
   }
   int64 mg = m2 / g;
   int64 t = int64(__extension__((__int128)(diff / g) * (p % mg + mg) % mg));
   m = m1 / g * m2;
   r = int64(__extension__(((__int128)m1 * t + r1) % m));
   return true;
}
$0
// ==== test ====
void solve() {
   for (int64 m1 = 1; m1 <= 12; m1++) {
      for (int64 m2 = 1; m2 <= 12; m2++) {
         for (int64 r1 = 0; r1 < m1; r1++) {
            for (int64 r2 = 0; r2 < m2; r2++) {
               int64 want = -1;
               for (int64 x = 0; x < lcm(m1, m2); x++) {
                  if (x % m1 == r1 && x % m2 == r2) {
                     want = x;
                     break;
                  }
               }
               int64 r = 0, m = 0;
               bool ok = crt(r1, m1, r2, m2, r, m);
               assert(ok == (want >= 0));
               if (ok) {
                  assert(r == want && m == lcm(m1, m2));
               }
            }
         }
      }
   }
   int64 r = 0, m = 0;
   assert(crt(-1, 4, 2, 3, r, m) && r == 11 && m == 12);   // 余数是负数也行
   // 大模数不溢出
   assert(crt(3, 1000000007, 5, 998244353, r, m));
   assert(r % 1000000007 == 3 && r % 998244353 == 5);

   return;
}
