# TODO

## 支持 C++

目标：同一个插件、同一个结果面板。打开 Go 文件就按 Go 处理，打开 C++ 文件就按 C++ 处理，两种语言共用同一套目录结构，各有各的模板、片段和编译方式。

状态：设计已全部确定（2026-12-11），按下面「发布计划」分四个版本实现。

前提：本机要有 C++ 编译器。2026-12-09 检查过，这台电脑找不到 `g++` / `clang++`。Windows 装 WinLibs MinGW-w64（UCRT）：`winget install BrechtSanders.WinLibs.POSIX.UCRT`。

---

## 一、语言判定

- 侧边栏、运行、折叠、`Alt+3`，全部按**当前打开文件的后缀**决定语言：`.go` 按 Go，`.cpp` 按 C++。两种语言永远同时可用。
- 设置里的「接题语言」只决定浏览器接题时生成 `main.go` + `main_test.go` 还是 `main.cpp` + `main_test.cpp`。
- 片段由 VS Code 按 languageId 自动区分，不受设置影响。
- `activationEvents` 增加 `onLanguage:cpp`。

## 二、设置

使用 VS Code 自带的「扩展设置」页面（`@ext:funcdfs.gocph`），不做侧边栏设置页。顺序：

1. **接题语言**：Go / C++。
2. **C++ 编译器**：默认空 = 按系统自动选（Windows / Linux 用 `g++`，Mac 用 `clang++`）。
3. **C++ 编译参数**：默认空 = 用插件内置的当前系统默认值（见第三节）；填了就完全按填的来，不与默认值合并。说明里列出三个系统的默认值。
4. **C++ 预设**：标准（默认）/ 加 sanitizer（只在 Linux、Mac 生效，追加 `-fsanitize=address,undefined -fno-sanitize-recover`）。
5. **Go 运行方式**：下拉框

   | 选项 | 实际执行的命令 | 行为 |
   | --- | --- | --- |
   | 标准编译（默认） | `go build` | 正常编译 |
   | 关闭优化和内联 | `go build -gcflags "all=-N -l"` | 调试用，断点和变量更准确，运行更慢 |
   | 开启竞态检测 | `go build -race` | 检查并发问题，运行更慢 |
   | 去掉调试信息 | `go build -ldflags "-s -w"` | 程序更小，速度不变 |
   | 自定义 | 用下面「Go 编译参数」 | 预置都不合适时自己写 |

6. **Go 编译参数**：仅在「自定义」时使用。
7. 其余已有选项（超时时间、结果面板、Companion 端口、自动折叠……）排在后面，逐个补清晰说明。
8. **忽略标准错误**：保留，**默认改为打开**。打开时 stderr 不影响判定；关掉时 stderr 非空就判失败。stderr 一律显示在面板里每个用例已有的 stderr 区域。

## 三、C++ 编译与运行

实际命令：`<编译器> <编译参数> <插件自动添加的选项> main.cpp -o <程序>`。插件自动添加的选项：`-include` 预编译汇总头、`-I` 插件自带头文件目录。

默认编译参数（以 tourist 的参数为基础，标准改 `c++2b`，去掉 `-DLOCAL`）：

- **Windows（g++）**

  ```
  -std=c++2b -O2 -Wall -Wextra -pedantic -Wshadow -Wformat=2 -Wfloat-equal -Wconversion -Wlogical-op -Wshift-overflow=2 -Wduplicated-cond -Wcast-qual -Wcast-align -D_GLIBCXX_DEBUG -fmax-errors=1 -Wl,--stack=536870912
  ```

- **Linux（g++）**：同上去掉 `-Wl,--stack=...`；运行程序时通过 `sh -c 'ulimit -s unlimited && exec ./prog'` 启动。
- **Mac（clang++）**

  ```
  -std=c++2b -O2 -Wall -Wextra -pedantic -Wshadow -Wformat=2 -Wfloat-equal -Wconversion -Wshift-overflow -Wcast-qual -Wcast-align -D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG -ferror-limit=1 -Wl,-stack_size,0x20000000
  ```

  Mac 没有 `<bits/stdc++.h>`，插件自带一份（基于 `funcdfs/Algorithm` 的 `Faster/stdc++_original.h`）放进 `-I` 目录。栈参数与 sanitizer 能否共存，在 CI 上验证；不能共存时 sanitizer 预设去掉栈参数。

### 预编译头

- 汇总头 = `<bits/stdc++.h>` + `dbg.h`，预编译一次存在插件的 globalStorage。
- 缓存键 = 编译器路径与版本 + 最终编译参数 + 头文件内容的哈希。任一变化自动重建。
- 首次重建时面板显示「正在预编译头文件」。
- GCC 用 `.gch`，clang 用 `.pch`；两者都通过 `-include <汇总头>` 自动命中。实现时验证失效时是报错还是静默忽略，并做好自动重建。

## 四、`main_test.cpp`

按 C++ 自己的写法，本身是合法 C++（编辑器不报错），不参与编译；插件按 `cases = {` 和 `};` 定位用例区域读写。每个用例上下留两三行空行，方便手动复制修改。头部注释和末尾白板格式与 Go 相同。

```cpp
// Contest: Codeforces Round 900 (Div. 2) - C. Xxx
// URL: https://codeforces.com/contest/xxxx/problem/C
// 本文件由 GoCPH 维护：只保存用例和白板，不参与编译。
// 用例可以在 GoCPH 面板里修改，也可以直接改下面的 cases。

#include <string>
#include <vector>

struct Case {
    std::string in;   // 输入
    std::string out;  // 期望输出
};

std::vector<Case> cases = {



    // ---------- 用例 1 ----------
    {
        R"(
3
1 2 3
)",
        R"(
6
)",
    },



    // ---------- 用例 2 ----------
    {
        R"(
...
)",
        R"(
...
)",
    },



};

/*
白板
*/
```

- 面板写回时「用例 N」按顺序重新编号。
- 用例内容含 `)"` 时自动改用 `R"gocph(...)gocph"`。

## 五、dbg 与 `Alt+3`

### `Alt+3` = 切换调试行的注释（Go 和 C++ 都是）

- 不再复制代码，提交时用户自己手动复制。
- 调试行：去掉缩进后以 `dbg(` 开头的整行；C++ 另外包括 `eprint(`、`eprintln(`。和其他代码写在同一行的、跨多行的调用不处理。
- 规则：文件里只要还有一行没注释的调试行，就全部注释；已经全部注释，就全部取消注释。注释统一写成 `// dbg(...)`，取消时只认这种写法。
- **Go 额外处理 `dbg` 函数本身**：从 `func dbg(` 到其后第一个只有 `}` 的行，整段跟调用行一起切换。骨架里加 `var _, _ = runtime.Caller, strings.Index` 保证导入始终被使用。切换后重新折叠骨架。

### C++ 的 `dbg.h`

- 来源：`funcdfs/Algorithm` 的 `Faster/win_dbg.h`（改自 sharkdp/dbg-macro）。**用 C++23 重写成完整优化版**，不是精简版。
- 插件自带，本地编译时通过预编译汇总头自动可用，代码里不写 `#include`，模板里没有 `#ifdef LOCAL`。
- 输出格式与 Go 一致：`L12  x = 3  v = {1, 2, 3}`（字面量只打印值），只写到 stderr。
- 提供 `dbg(...)`（返回最后一个参数，可写在表达式里）、`eprint(...)`、`eprintln(...)`。
- 支持：基本类型、`string` / `string_view` / `char`、`__int128`、`pair`、`tuple`、所有可遍历容器（可嵌套）、`optional`、`variant`、`bitset`、C 数组、带 `operator<<` 的自定义类型；容器过长时截断并显示长度。
- 不要文件路径、类型名、`#pragma message` 警告。

### 颜色（Go 和 C++ 统一）

- `dbg` 始终输出 16 色标准 ANSI 码：行号、变量名、值、分隔符各一种颜色。
- 面板的 stderr 区域解析 SGR 颜色码，映射到 VS Code 主题变量 `--vscode-terminal-ansi*`，深色 / 浅色主题自动跟随；其他转义码去掉。

### Go 骨架改进

- `dbg` 增强：加颜色；map 按 key 排序打印；结构体带字段名打印；显示行号与变量名。
- 读取失败：不再只打印一行，直接退出，并在面板里显示「读第几个值时失败、期望什么类型」。
- 骨架是折叠的，可以随意加东西，以写起来顺手为准。

## 六、C++ 模板

以用户自己的模板（`funcdfs/Algorithm` 的 `Z_config/vscode/algorithm_cpp.json` 里的 `cp`、`tt`、`ttna`）为准，保留所有 define、Go 风格类型别名、`operator>>` / `operator<<`、`__init_io`、`Min` / `Max`、`#pragma region github_funcdfs` 折叠区。只改：

- 删掉 `#ifdef LOCAL ... #endif` 一段（`dbg` 由插件提供，提交前 `Alt+3` 注释）。
- `operator<<` 参数改为 `const` 引用，支持输出临时值。
- 删掉 `print` / `println` 宏，改用 C++23 的 `std::print` / `std::println`（用法不变，不再和 `std::print` 冲突）。
- `tt`、`ttna` 里的 `dbg(_case);` 保留。
- 自动折叠增加识别 `#pragma region github_funcdfs` / `#pragma endregion github_funcdfs`。

## 七、C++ 片段库

- 放在 `extension/snippets/cpp/`，类别目录与 Go 一致（`dp`、`graph`、`math`、`data-structure`、`string` ……）。
- 来源：用户自己的 57 个片段 + `the-tourist/algo` 的代码**直接搬过来**（用户自用工具，已确认可以照抄），在此基础上按用户风格补充扩写。重复的合并，目标约 150 个。
- 同一算法 Go 与 C++ 用相同前缀。
- 每个片段说明写「做什么」和「怎么用」。
- 补全与 Tab 的默认行为给 C++ 也设一份，和 Go 相同。
- 测试：每个片段放进模板里实际编译一次。

## 八、要改的代码

| 现在写死成 Go 的地方 | 改成 |
| --- | --- |
| `judge/compile.ts` 固定 `go build` | 按语言选编译命令；C++ 加预编译头和 `-I` |
| `judge/run.ts` 直接运行程序 | Linux 下 C++ 用 `ulimit -s unlimited` 包一层 |
| `problem/testFile.ts` 只解析 `main_test.go` | 每种语言一个用例文件读写实现 |
| `problem/layout.ts` 只认 `.go` 和 `main.go` / `main_test.go` | 再认 `.cpp` 和 `main.cpp` / `main_test.cpp` |
| `problem/create.ts` 接题只生成 Go | 按「接题语言」生成 |
| `editor/autoFold.ts` 只识别 `// #region main` | 再识别 `#pragma region github_funcdfs` |
| `commands.ts` 的 `copyCode` | 换成「切换调试行注释」 |
| `settings.ts` / `package.json` | 第二节的设置 |
| 片段与补全默认设置只对 Go | 加一份 C++ |
| 面板 stderr 区域纯文本 | 解析 ANSI 颜色 |

先把语言相关的部分抽成每种语言一份的配置（文件后缀、源文件与用例文件名、编译、用例读写、模板、折叠标记、调试行规则），Go 先迁移到这份配置且行为不变，再加 C++。

## 九、发布计划

1. **3.2（只动 Go）✅ 代码已完成（2026-12-11），未发版**：设置项整理、「忽略标准错误」默认打开、stderr 颜色、Go `dbg` 增强与颜色、`Alt+3` 切换、读取失败提示、`gocph read=N` 从 stderr 移除并改为「输入没读完」提醒。
   - 语言配置抽象挪到 3.3：等有了 C++ 这第二种语言再抽，避免只有一种实现时抽错形状。
   - 设置里的「接题语言」和 C++ 相关项也随 3.3 一起加。
2. **3.3 ✅ 代码已完成（2026-12-11）**：语言配置抽象 + C++ 跑起来：编译、`main_test.cpp`、接题、自动折叠、三个模板、Linux 的 `ulimit`。**`dbg.h` 从 3.4 提前到这里**（模板里有 `dbg(_case)`，没有它编译不过）。
   - 模板以用户 2026 年最新写法为底：`#pragma region headers_and_definitions`、`cin.exceptions(...)`、3 空格缩进；保留 `print` / `println` 宏（旧 snippets 依赖）。
   - 读取失败：`dbg.h` 装 terminate 处理函数，先刷出已有输出，再给中文提示，退出码 1。
   - Windows 默认参数额外加 `-static`，编译器不在 PATH 里也能运行；找编译器时会去 winget / MSYS2 的安装目录找。
   - CI 新增 extension job（Ubuntu，跑 `npm run check`，含 g++ 实际编译模板）。
3. **3.4 ✅（2026-12-11）**：预编译头（缓存在 globalStorage，键=编译器+版本+参数+头文件内容）、插件自带 `bits/stdc++.h`（`-idirafter`，g++ 自带的优先）、CI 插件任务加 macOS。
4. **3.5 ✅（2026-12-11）**：C++ 片段库 178 条（用户旧 snippets + tourist 代码，按用户风格改写），源文件 + assert 测试在 `snippets/cpp-src/`，`npm run gen:cpp` 生成；GCC-only（pb_ds）标 `// requires: gcc`。

## 十、测试

- ✅ GitHub Actions 跑 Windows（MSYS2 g++）、Linux、Mac 三个系统：实际编译模板、`dbg.h`、全部片段、预编译头。端到端跑样例由本地 `npm run test:vscode` 覆盖。
- 单元测试覆盖：`main_test.cpp` 读写往返、`Alt+3` 切换规则（含 Go 的 `dbg` 函数整段）、ANSI 解析、预编译缓存键。
