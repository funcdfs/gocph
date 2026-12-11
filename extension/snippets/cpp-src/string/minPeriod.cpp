// prefix: minPeriod
// description: 最小循环节：整个字符串是由哪段最短的前缀重复若干次拼成的，返回这段的长度；不是重复拼成的就返回它自己的长度。用法：int p = minPeriod(s);
// scope: global
// ==== snippet ====
// 最小循环节：p = n - pi[n - 1]，能整除 n 才是整段重复
int minPeriod(const string &s) {
   int n = int(s.size());
   vector<int> pi(n, 0);
   for (int i = 1; i < n; i++) {
      int j = pi[i - 1];
      while (j > 0 && s[i] != s[j]) {
         j = pi[j - 1];
      }
      if (s[i] == s[j]) {
         j++;
      }
      pi[i] = j;
   }
   int p = n - pi[n - 1];
   return n % p == 0 ? p : n;
}
$0
// ==== test ====
void solve() {
   assert(minPeriod("abcabcabc") == 3);
   assert(minPeriod("aaaa") == 1);
   assert(minPeriod("abcab") == 5);
   assert(minPeriod("abab") == 2 && minPeriod("x") == 1);

   return;
}
