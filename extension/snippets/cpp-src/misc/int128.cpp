// prefix: int128
// description: 128 位整数 int128（约 ±1.7e38），两个 int64 相乘不溢出。补上 cin >> / cout << （标准库不支持直接读写）。用法：int128 x; cin >> x; cout << x * x;
// scope: global
// ==== snippet ====
__extension__ using int128 = __int128;   // __extension__：-pedantic 下不报警告
__extension__ using uint128 = unsigned __int128;
istream &operator>>(istream &in, int128 &x) {
   string s;
   in >> s;
   x = 0;
   bool neg = false;
   for (char c : s) {
      if (c == '-') {
         neg = true;
      } else {
         x = x * 10 + (c - '0');
      }
   }
   if (neg) {
      x = -x;
   }
   return in;
}
ostream &operator<<(ostream &out, int128 x) {
   if (x == 0) {
      return out << '0';
   }
   bool neg = x < 0;
   string s;
   while (x != 0) {
      int d = int(x % 10);   // 负数时 d 是负的，这样最小值也不会溢出
      s += char('0' + (neg ? -d : d));
      x /= 10;
   }
   if (neg) {
      s += '-';
   }
   reverse(s.begin(), s.end());
   return out << s;
}
$0
// ==== test ====
void solve() {
   istringstream iss("-170141183460469231731687303715884105728 99999999999999999999");
   auto *old = cin.rdbuf(iss.rdbuf());
   int128 a = 0, b = 0;
   cin >> a >> b;
   cin.rdbuf(old);
   ostringstream oss;
   oss << a << ' ' << b << ' ' << int128(1000000007) * int128(1000000007LL * 1000000) << ' ' << int128(0);
   assert(oss.str() == "-170141183460469231731687303715884105728 99999999999999999999 1000000014000000049000000 0");
   uint128 u = uint128(1) << 100;
   assert(u > uint128(numeric_limits<uint64>::max()));

   return;
}
