#pragma region headers_and_definitions // clang-format off
#include <bits/stdc++.h>
using namespace std; /* golang types */
/* int  int8  int16   int32   int64  */ using int8 = signed char; using int16 = short; using int32 = int; using int64 = long long;
/* uint uint8 uint16  uint32  uint64 */ using uint8 = unsigned char; using uint16 = unsigned short; using uint32 = unsigned int; using uint64 = unsigned long long;
/* byte rune  float32 float64        */ using byte = unsigned char; using rune = int; using float32 = float; using float64 = double;
template <class T> istream &operator>> (istream &in  , vector<T>                 &a)  { for (auto &x : a) { in >> x; } return in; }
template <class T> ostream &operator<< (ostream &out , const vector<T>           &a)  { int n = int(a.size()); if (!n) { return out; } out << a[0]; for (int i = 1; i < n; i++) { out << ' ' << a[i]; } return out; }
template <class T> istream &operator>> (istream &in  , valarray<T>               &a)  { for (auto &x : a) { in >> x; } return in; }
template <class T> ostream &operator<< (ostream &out , const valarray<T>         &a)  { int n = int(a.size()); if (!n) { return out; } out << a[0]; for (int i = 1; i < n; i++) { out << ' ' << a[i]; } return out; }
template <class T> ostream &operator<< (ostream &out , const vector<vector<T>>   &a)  { int n = int(a.size()); if (!n) { return out; } out << a[0]; for (int i = 1; i < n; i++) { out << '\n' << a[i]; } return out; }
template <class T> ostream &operator<< (ostream &out , const vector<valarray<T>> &a)  { int n = int(a.size()); if (!n) { return out; } out << a[0]; for (int i = 1; i < n; i++) { out << '\n' << a[i]; } return out; }
struct __init_io { __init_io() { std::cout << fixed << setprecision(       15   ); cin.tie(nullptr); cin.exceptions(ios::badbit | ios::failbit); ios::sync_with_stdio(false);  }} _github_funcdfs; // Global instance
#define endl '\n'
auto solve(int _case) -> void; int32 main() { int testCaseCnt = 0; cin >> testCaseCnt; for (int _case = 1; _case <= testCaseCnt; _case++) { solve(_case); } return 0; }
#define print(...)    std::cout << format(__VA_ARGS__)
#define println(...)  std::cout << format(__VA_ARGS__) << '\n'
template<class T1, class T2> bool Min(T1& a, const T2& b) { return b < a ? a = b, true : false; }
template<class T1, class T2> bool Max(T1& a, const T2& b) { return a < b ? a = b, true : false; }
#pragma endregion headers_and_definitions   // clang-format on

// ----------------------------- /* Start of useful functions */ -----------------------------


auto solve(int _case) -> void {
   // dbg(_case);

   int a, b;
   cin >> a >> b;
   string s; 
   cin >> s;
   const int N = ssize(s); 
   vector<int> f(N+1, 0); 
   vector<int> last_one_index(N+1, -1); 

   for (int i = 1; i <= N; i++) {
      if (s[i-1] == '0') {
         f[i] = f[i-1]; 
         last_one_index[i] = last_one_index[i-1]; 
      } else {
         // s[i-1] == '1'
         last_one_index[i] = i; 
         int k = last_one_index[i-1];
         if (k == -1) {
            f[i] = a; 
         } else {
            f[i] = f[k] + min((i-k-1)*b, a);
         }
      }
   }
   
   println("{}", f[N]);

   return;
}

// ----------------------------- /* End of useful functions */ -------------------------------