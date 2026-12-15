// gocph-dbg.h —— GoCPH 本地调试用的 dbg / eprint / eprintln（C++23）
//
// 插件编译时通过 -include 自动带上：代码里不用写 #include，也不用 #ifdef LOCAL。
// 提交前按 Alt+3 把所有 dbg / eprint / eprintln 行注释掉，评测机上就没有任何调试代码。
//
//   dbg(n, a[i], f(x, y));   // L12  n = 5  a[i] = 3  f(x, y) = 7
//   int x = dbg(g(1)) + 1;   // dbg 返回最后一个参数，可以写在表达式中间
//   eprintln("i = {}", i);   // 按 std::format 的写法打印到标准错误
//
// 能打印：数字、bool、char、字符串、__int128、pair、tuple、optional、variant、bitset、
//         vector / array / C 数组 / set / map / deque / string_view 等一切可遍历的容器（可嵌套）、
//         stack / queue / priority_queue、带 operator<< 的自定义类型。
// 二维容器（vector<vector<int>> 这种）一行一行打印；容器超过 MAX_ITEMS 个元素只打印前面的，并写出总个数。
// 颜色与 Go 的 dbg 一致：行号灰色、表达式青色、值黄色；GoCPH 面板按 VS Code 主题显示这些颜色。
//
// 改写自 https://github.com/funcdfs/Algorithm 的 Faster/win_dbg.h（原型为 sharkdp/dbg-macro）。

#pragma once
#pragma GCC system_header  // 本文件不受 -Wall -Wconversion -pedantic 等警告影响

// GCC 15+ 的 <bits/stdc++.h> 不再包含 <cassert>，这里补上，代码里的 assert 照常可用
#include <cassert>
#include <algorithm>
#include <bitset>
#include <cctype>
#include <cstdlib>
#include <exception>
#include <concepts>
#include <cstddef>
#include <format>
#include <iostream>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace gocph_dbg {

// ----------------------------- 颜色与限制 -----------------------------

inline constexpr const char *COLOR_LINE = "\033[90m";
inline constexpr const char *COLOR_NAME = "\033[36m";
inline constexpr const char *COLOR_VALUE = "\033[33m";
inline constexpr const char *COLOR_RESET = "\033[0m";

/** 一个容器最多打印多少个元素，再多只写总个数 */
inline constexpr std::size_t MAX_ITEMS = 64;

// ----------------------------- 类型判断 -----------------------------

__extension__ using int128 = __int128;
__extension__ using uint128 = unsigned __int128;

template <class T> struct is_pair : std::false_type {};
template <class A, class B> struct is_pair<std::pair<A, B>> : std::true_type {};

template <class T> struct is_tuple : std::false_type {};
template <class... Ts> struct is_tuple<std::tuple<Ts...>> : std::true_type {};

template <class T> struct is_optional : std::false_type {};
template <class T> struct is_optional<std::optional<T>> : std::true_type {};

template <class T> struct is_variant : std::false_type {};
template <class... Ts> struct is_variant<std::variant<Ts...>> : std::true_type {};

template <class T> struct is_bitset : std::false_type {};
template <std::size_t N> struct is_bitset<std::bitset<N>> : std::true_type {};

template <class T>
concept StringLike = std::convertible_to<const T &, std::string_view>;

template <class T>
concept Streamable = requires(std::ostream &os, const T &v) { os << v; };

/** set / map 这类有 key 的容器 */
template <class T>
concept MapLike = requires {
   typename T::key_type;
   typename T::mapped_type;
} && std::ranges::input_range<const T>;

/** stack / queue / priority_queue：有底层容器，但不能直接遍历 */
template <class T>
concept Adaptor = requires { typename T::container_type; } && !std::ranges::input_range<const T>;

template <class T>
concept Range = std::ranges::input_range<const T> && !StringLike<T>;

/** 元素本身也是容器（字符串除外）：二维容器 */
template <class T>
concept Range2D = Range<T> && Range<std::ranges::range_value_t<const T>>;

// ----------------------------- 打印单个值 -----------------------------

template <class T> void write(std::ostream &os, const T &v);

inline std::string int128_to_string(uint128 x) {
   if (x == 0) {
      return "0";
   }
   std::string s;
   while (x > 0) {
      s += char('0' + int(x % 10));
      x /= 10;
   }
   std::ranges::reverse(s);
   return s;
}

inline std::string int128_to_string(int128 x) {
   // -(x + 1) + 1 避免 x 为最小值时取负溢出
   return x < 0 ? "-" + int128_to_string(uint128(-(x + 1)) + 1) : int128_to_string(uint128(x));
}

/** 取出 stack / queue / priority_queue 的底层容器（标准规定它是 protected 成员 c） */
template <Adaptor A>
const typename A::container_type &underlying(const A &a) {
   struct Hack : A {
      static const typename A::container_type &get(const A &x) { return x.*(&Hack::c); }
   };
   return Hack::get(a);
}

/** 依次打印区间里的元素，超过 MAX_ITEMS 个只打印前面的 */
template <class R, class F>
void write_items(std::ostream &os, const R &r, const char *sep, F &&each) {
   std::size_t i = 0;
   for (const auto &x : r) {
      if (i == MAX_ITEMS) {
         os << sep << "…";
         break;
      }
      if (i > 0) {
         os << sep;
      }
      each(x);
      i++;
   }
   if constexpr (std::ranges::sized_range<const R>) {
      if (std::size_t n = std::size_t(std::ranges::size(r)); n > MAX_ITEMS) {
         os << " (共 " << n << " 个)";
      }
   }
}

template <class T>
void write(std::ostream &os, const T &v) {
   using U = std::remove_cvref_t<T>;
   if constexpr (std::is_same_v<U, bool>) {
      os << (v ? "true" : "false");
   } else if constexpr (std::is_same_v<U, char>) {
      os << '\'' << v << '\'';
   } else if constexpr (std::is_same_v<U, signed char> || std::is_same_v<U, unsigned char>) {
      os << int(v);  // int8 / uint8 / byte 当数字打印
   } else if constexpr (std::is_same_v<U, int128> || std::is_same_v<U, uint128>) {
      os << int128_to_string(v);
   } else if constexpr (std::is_floating_point_v<U>) {
      os << std::format("{}", v);  // 最短且不丢精度的写法
   } else if constexpr (std::is_arithmetic_v<U>) {
      os << v;
   } else if constexpr (StringLike<U>) {
      os << '"' << std::string_view(v) << '"';
   } else if constexpr (is_pair<U>::value) {
      os << '(';
      write(os, v.first);
      os << ", ";
      write(os, v.second);
      os << ')';
   } else if constexpr (is_tuple<U>::value) {
      os << '(';
      std::apply(
         [&](const auto &...xs) {
            std::size_t i = 0;
            ((os << (i++ > 0 ? ", " : ""), write(os, xs)), ...);
         },
         v);
      os << ')';
   } else if constexpr (is_optional<U>::value) {
      if (v) {
         write(os, *v);
      } else {
         os << "nullopt";
      }
   } else if constexpr (is_variant<U>::value) {
      std::visit([&](const auto &x) { write(os, x); }, v);
   } else if constexpr (is_bitset<U>::value) {
      os << v;
   } else if constexpr (MapLike<U>) {
      os << '{';
      write_items(os, v, ", ", [&](const auto &kv) {
         write(os, kv.first);
         os << ": ";
         write(os, kv.second);
      });
      os << '}';
   } else if constexpr (Range<U>) {
      os << '{';
      write_items(os, v, ", ", [&](const auto &x) { write(os, x); });
      os << '}';
   } else if constexpr (Adaptor<U>) {
      if constexpr (requires { v.top(); typename U::value_compare; }) {
         // priority_queue：按弹出顺序打印
         U copy = v;
         std::vector<typename U::value_type> items;
         while (!copy.empty()) {
            items.push_back(copy.top());
            copy.pop();
         }
         write(os, items);
      } else {
         write(os, underlying(v));  // stack 从栈底到栈顶，queue 从队头到队尾
      }
   } else if constexpr (Streamable<U>) {
      os << v;
   } else {
      os << "<无法打印>";
   }
}

/** 顶层的值：二维容器一行一行打印，方便看网格 */
template <class T>
void write_top(std::ostream &os, const T &v) {
   if constexpr (Range2D<std::remove_cvref_t<T>> && !MapLike<std::remove_cvref_t<T>>) {
      if (std::ranges::empty(v)) {
         os << "{}";
         return;
      }
      os << "{\n";
      write_items(os, v, ",\n", [&](const auto &row) {
         os << "  ";
         write(os, row);
      });
      os << "\n}";
   } else {
      write(os, v);
   }
}

// ----------------------------- dbg 本体 -----------------------------

/** 把 #__VA_ARGS__ 按顶层逗号拆成每个参数的原文；括号、模板尖括号和字符串里的逗号不拆 */
inline std::vector<std::string_view> split_names(std::string_view s) {
   std::vector<std::string_view> names;
   int depth = 0;
   int angle = 0;
   char quote = 0;
   std::size_t start = 0;
   auto is_ident = [](char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; };
   auto push = [&](std::size_t end) {
      std::string_view name = s.substr(start, end - start);
      while (!name.empty() && name.front() == ' ') {
         name.remove_prefix(1);
      }
      while (!name.empty() && name.back() == ' ') {
         name.remove_suffix(1);
      }
      names.push_back(name);
   };
   for (std::size_t i = 0; i < s.size(); i++) {
      char c = s[i];
      char prev = i > 0 ? s[i - 1] : ' ';
      char next = i + 1 < s.size() ? s[i + 1] : ' ';
      if (quote != 0) {
         if (c == '\\') {
            i++;
         } else if (c == quote) {
            quote = 0;
         }
      } else if (c == '"' || c == '\'') {
         quote = c;
      } else if (c == '(' || c == '[' || c == '{') {
         depth++;
      } else if (c == ')' || c == ']' || c == '}') {
         depth--;
      } else if (c == '<' && is_ident(prev) && next != '<' && next != '=') {
         angle++;  // 紧跟在名字后面的 < 当作模板参数开始：map<int, string>
      } else if (c == '>' && angle > 0 && prev != '-') {
         angle--;
      } else if (c == ',' && depth == 0 && angle == 0) {
         push(i);
         start = i + 1;
      }
   }
   if (!s.empty()) {
      push(s.size());
   }
   return names;
}

/** 参数原文本身就是字面量（"HI"、'c'、42、true）时，只打印值，不再重复写一遍名字 */
inline bool is_literal(std::string_view name) {
   if (name.empty()) {
      return true;
   }
   const char front = name.front(), back = name.back();
   if (name.size() >= 2 && (front == '"' || front == '\'') && back == front) {
      return true;   // "hi"、'c'
   }
   if (name == "true" || name == "false" || name == "nullptr") {
      return true;
   }
   std::string_view num = name.front() == '-' ? name.substr(1) : name;   // 42、-1、1e9、3.14、1'000'000
   return !num.empty() && num.front() >= '0' && num.front() <= '9' &&
          std::ranges::all_of(num, [](char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == '\''; });
}

/** 一个参数：名字 = 值；多个参数之间空两格 */
template <class T>
void write_arg(std::ostream &os, std::string_view name, const T &v) {
   os << "  ";
   if (!is_literal(name)) {
      os << COLOR_NAME << name << COLOR_RESET << COLOR_LINE << " = " << COLOR_RESET;
   }
   std::ostringstream value;
   write_top(value, v);
   os << COLOR_VALUE << value.str() << COLOR_RESET;
}

template <class T> T &&last(T &&t) { return std::forward<T>(t); }

template <class T, class... Ts>
decltype(auto) last(T &&, Ts &&...ts) {
   return last(std::forward<Ts>(ts)...);
}

template <class... Ts>
decltype(auto) dbg_impl(int line, std::string_view exprs, Ts &&...args) {
   std::ostringstream os;
   os << COLOR_LINE << 'L' << line << COLOR_RESET;
   const auto names = split_names(exprs);
   std::size_t i = 0;
   ((write_arg(os, i < names.size() ? names[i] : std::string_view{}, args), i++), ...);
   os << '\n';
   std::cerr << os.str() << std::flush;
   if constexpr (sizeof...(Ts) > 0) {
      return last(std::forward<Ts>(args)...);
   }
}

// ----------------------------- 读取失败的提示 -----------------------------

/**
 * 模板里 cin.exceptions(badbit | failbit) 让读取失败直接抛异常。默认只会打印一句
 * terminate called after throwing ... iostream error，这里换成中文提示：
 * 先把已经输出的内容刷出去（与 Go 模板一致），再说明原因，然后以退出码 1 结束。
 */
[[noreturn]] inline void on_terminate() {
   std::cout.flush();
   try {
      if (auto e = std::current_exception()) {
         std::rethrow_exception(e);
      }
   } catch (const std::ios_base::failure &) {
      std::cerr << "\033[31m[gocph] 读取失败：输入已经读完，或者读到的内容和变量类型对不上\033[0m\n";
      std::_Exit(1);
   } catch (const std::exception &e) {
      std::cerr << "\033[31m[gocph] 未捕获的异常: " << e.what() << "\033[0m\n";
   } catch (...) {
      std::cerr << "\033[31m[gocph] 未捕获的异常\033[0m\n";
   }
   std::abort();
}

inline const bool terminate_installed = [] {
   std::set_terminate(on_terminate);
   return true;
}();

}  // namespace gocph_dbg

// dbg(a, b, ...)：打印行号、每个参数的原文和值，返回最后一个参数
#define dbg(...) ::gocph_dbg::dbg_impl(__LINE__, #__VA_ARGS__ __VA_OPT__(, ) __VA_ARGS__)

// eprint / eprintln：按 std::format 的写法打印到标准错误
#define eprint(...) (::std::cerr << ::std::format(__VA_ARGS__))
#define eprintln(...) (::std::cerr << ::std::format(__VA_ARGS__) << '\n')
