// GoCPH 为 Mac（clang++ + libc++）提供的 <bits/stdc++.h>：一次包含所有标准头文件。
// libc++ 没有这个文件，插件只在 Mac 上通过 -I 把本目录加进头文件搜索路径；
// Windows / Linux 的 g++ 自带同名文件，不会用到这里。
// 每个头文件都用 __has_include 判断，编译器版本较老、缺少某个头文件时直接跳过。

#ifndef GOCPH_BITS_STDCXX_H
#define GOCPH_BITS_STDCXX_H

// C 标准库
#include <cassert>
#include <cctype>
#include <cerrno>
#include <cfloat>
#include <climits>
#include <clocale>
#include <cmath>
#include <csetjmp>
#include <csignal>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <cwctype>
#include <cinttypes>
#include <cfenv>
#include <cuchar>

// 输入输出
#include <fstream>
#include <iomanip>
#include <ios>
#include <iosfwd>
#include <iostream>
#include <istream>
#include <ostream>
#include <sstream>
#include <streambuf>

// 容器
#include <array>
#include <bitset>
#include <deque>
#include <forward_list>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <valarray>

// 算法、迭代器、工具
#include <algorithm>
#include <functional>
#include <iterator>
#include <limits>
#include <memory>
#include <new>
#include <numeric>
#include <random>
#include <ratio>
#include <regex>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <complex>
#include <exception>
#include <initializer_list>
#include <locale>
#include <scoped_allocator>
#include <system_error>
#include <typeindex>
#include <chrono>
#include <atomic>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <future>

// C++17
#include <any>
#include <optional>
#include <string_view>
#include <variant>
#if __has_include(<charconv>)
#include <charconv>
#endif
#if __has_include(<execution>)
#include <execution>
#endif
#if __has_include(<filesystem>)
#include <filesystem>
#endif
#if __has_include(<memory_resource>)
#include <memory_resource>
#endif

// C++20
#if __has_include(<bit>)
#include <bit>
#endif
#if __has_include(<compare>)
#include <compare>
#endif
#if __has_include(<concepts>)
#include <concepts>
#endif
#if __has_include(<format>)
#include <format>
#endif
#if __has_include(<numbers>)
#include <numbers>
#endif
#if __has_include(<ranges>)
#include <ranges>
#endif
#if __has_include(<span>)
#include <span>
#endif
#if __has_include(<source_location>)
#include <source_location>
#endif
#if __has_include(<version>)
#include <version>
#endif

// C++23
#if __has_include(<expected>)
#include <expected>
#endif
#if __has_include(<print>)
#include <print>
#endif
#if __has_include(<mdspan>)
#include <mdspan>
#endif

#endif  // GOCPH_BITS_STDCXX_H
