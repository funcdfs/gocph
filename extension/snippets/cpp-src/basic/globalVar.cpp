// prefix: globalVar
// description: 常用全局常量（数组上限、无穷大、精度、圆周率），外加一个程序启动时自动执行的全局初始化块，预处理放进去。
// scope: global
// ==== snippet ====
constexpr int MAX_N = int(2e5) + 10;
constexpr int INF = 0x3f3f3f3f;   // 两个相加也不会溢出 int
constexpr int64 INF64 = 0x3f3f3f3f3f3f3f3fLL;
constexpr float64 EPS = 1e-12;
constexpr float64 PI = numbers::pi;

int initGlobalVar = []() -> int {   // main 之前自动执行，放全局预处理
   $0
   return 0;
}();
// ==== test ====
void solve() {
   assert(INF + INF > 0 && INF64 > int64(1e18) && MAX_N > 200000);
   assert(abs(PI - acos(-1.0)) < EPS && initGlobalVar == 0);

   return;
}
