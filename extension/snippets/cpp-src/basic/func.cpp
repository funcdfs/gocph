// prefix: func
// description: 在函数里定义一个 lambda 小函数，按引用捕获外面所有变量。用法：auto f = [&](int x) -> int { ... }; f(3);
// scope: local
// ==== snippet ====
auto ${1:f} = [&](${2}) -> ${3:void} {
   $0
};
// ==== test ====
void solve() {
   SNIPPET
   f();

   return;
}
