// 兼容旧模板：旧代码里的 #ifdef LOCAL / #include <algo/dbg.h> 会找到这里，转到插件自带的 gocph-dbg.h。
// 插件编译时会加 -DLOCAL，所以旧模板的 dbg / eprint / eprintln 照常能用；提交到评测机时没有 LOCAL，走旧模板自己的空定义。
#pragma once
#include "../../gocph-dbg.h"
