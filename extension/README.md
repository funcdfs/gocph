# GoCPH — Go / C++ 算法竞赛测试运行器

<img src="https://raw.githubusercontent.com/funcdfs/gocph/main/extension/icon.png" width="96" alt="GoCPH" />

面向算法竞赛的 VS Code 扩展：一键跑样例、对拍输出、Competitive Companion 接题，外加一整套 Go 竞赛代码片段和 C++ 模板。打开 `.go` 文件按 Go 处理，打开 `.cpp` 文件按 C++ 处理。

## 功能

- **样例测试**：读取 `main_test.go` / `main_test.cpp` 中的用例，编译并逐个运行 `main.go` / `main.cpp`，实时展示 AC / WA / TLE / 编译错误与运行耗时。
- **C++ 支持**：g++（Mac 上 clang++）编译，默认参数以 tourist 的为基础；插件自带 `gocph-dbg.h`，本地编译时自动可用，模板里不用 `#ifdef LOCAL`。clangd / 微软 C/C++ 扩展也会自动配好（写用户设置里的 `clangd.fallbackFlags` / `C_Cpp.default.forcedInclude`，可在「配置C++语言服务」关掉），`dbg` 不会被标红。Windows 上找不到 `g++` 时自动去 winget / MSYS2 的安装位置找。设置「接题语言」决定接题时生成哪种语言。 第一次编译会把 `<bits/stdc++.h>` + `dbg.h` 预编译成头文件缓存（换编译器或改参数后自动重建），之后单次编译快一倍多；Mac 的 clang++ 没有 `<bits/stdc++.h>`，插件自带一份。
- **C++ 格式化**：插件接管 C++ 的「格式化文档」（`Ctrl+Shift+F` / `Shift+Alt+F`），统一使用插件内置的 clang-format 配置（来自 funcdfs/Algorithm 的 `.clang-format`），开箱即用；clang-format 可执行文件自动找（PATH、winget 的 WinLibs / LLVM、MSYS2、C/C++ 扩展自带的），找不到时提示安装。
- **编译结果复用**：源码内容和编译参数都没变时（比如只改了面板里的用例）直接复用上次编译出来的程序，不重复编译；Alt+1 连按也只按一次评测，不会互相打架。
- **状态栏实时反馈**：运行中显示进度（`运行中 2/3`），结束后显示 `全部通过 3/3` / `通过 1/3` / `编译失败`。
- **自动保存**：插件会把 VS Code 的 `files.autoSave` 保持打开（是 `off` 就改成 `afterDelay`，其他方式不动），改完代码不用按 `Ctrl+S`；`Alt+3` 和全部通过后的自动注释改完立即存盘。不想要可在设置「开启自动保存」关掉。
- **结果面板**：侧边栏 Webview 展示每个用例的输入、期望输出、实际输出与 stderr，可就地编辑用例后重跑。stderr 按颜色码上色，颜色跟随 VS Code 主题；输入没读完时会提醒还剩哪些数据。
- **调试输出**：模板自带 `dbg(a, b[i], f(x))`，打印行号、参数原文和值（结构体带字段名、map 按 key 排序）。`Alt+3` 把所有 `dbg` 调用行和 `dbg` 函数本身一起注释 / 取消注释。「全部运行」的用例都通过后会自动注释一次（只注释不取消，可在设置「全部通过后注释dbg」关掉），这一轮的调试输出仍留在面板里；面板切走再切回、在题目之间来回切，上一轮结果都还在。
- **读取失败即停**：读不到值或类型不对时，程序立刻退出，面板里显示是读第几个值时失败、期望什么类型。
- **Competitive Companion**：内置监听端口（默认 27121，与 CPH 兼容），浏览器插件一点即可生成题目目录、`main.go` 与带样例的 `main_test.go`。
- **代码片段**：166 条 Go 竞赛片段，按类别分层放在 `snippets/` 目录下分开维护，含五个主模板和常用算法模板（并查集、线段树、树链剖分、最短路、数位 DP、后缀数组、AC 自动机、凸包等）。 C++ 片段 178 条，前缀和 Go 一致（`dsu`、`segTree`、`dijkstra`、`modInt` …），源文件在 `snippets/cpp-src/`，由 `npm run gen:cpp` 生成到 `snippets/cpp/`。
- **自动折叠骨架**：插入模板后自动折叠 IO 骨架（Go 的 `// #region main`、C++ 的 `#pragma region headers_and_definitions`），只留下 `solve()`，且不打断 snippet 的 tabstop 跳转。
- **region 折叠支持**：内置 Go 的 `// #region` 与 C++ 的 `#pragma region` 折叠区域识别（gopls、clangd 不一定提供），折叠箭头始终可用。

## 补全与 Tab 的行为（只对 Go / C++ 文件生效）

这些设置由插件提供默认值，装好即生效，不用手动配置：

- **零延迟弹出**：`editor.quickSuggestionsDelay` 设为 `0`，打完字母补全列表立刻出来；词建议只扫当前文件（`wordBasedSuggestions: currentDocument`），不扫整个工作区。
- **Tab 不选 snippet**：补全列表弹出时按 Tab 只做缩进，打字不被打断。
- **回车采用**：想用列表里选中的那一项，按回车；不做选择时，默认选中的是第一项。
- **插件片段排最前**：输入前缀后，插件的 snippet 永远排在补全列表最上面，其次是关键字等其他候选。
- **上下键选择**：用上下键在列表里移动；左右键保持 VS Code 默认的翻页。
- **Tab 跳转位置**：插入片段后，按 Tab 依次跳到每个可以修改的位置，最后停在该接着写代码的地方。

如果你在 VS Code 用户设置里手动改过这几项（`editor.tabCompletion`、`editor.snippetSuggestions` 等），手动设置的值优先于插件的默认值。

## 快捷键

| 快捷键 | 命令 |
| --- | --- |
| `Alt+1` | GoCPH: 运行所有测试（焦点在面板里时也能按） |
| `Alt+2` | GoCPH: 停止运行测试（焦点在面板里时也能按） |
| `Alt+3` | GoCPH: 注释 / 取消注释调试代码（焦点在面板里时也能按） |
| `Ctrl+Shift+F`（C++ 文件里） | 格式化文档（走插件内置的 clang-format 配置） |

## 主要代码片段

片段按类别分文件，条目多的类别再分一层子目录：

```
snippets/
├── templates.json            Go 模板：cp / cpf / tt / ttf / ttna
├── cpp/                      C++ 片段（由 snippets/cpp-src 生成，目录结构和 Go 一样）+ templates.json 模板 cp / tt / ttna
├── cpp-src/                  C++ 片段源文件：每个片段一个 .cpp，带 assert 测试
├── io.json                   读入与输出
├── basic.json                排序、查找、前缀和、位运算、循环等基本操作
├── dp.json                   动态规划与背包
├── string.json               字符串
├── geometry.json             计算几何
├── misc.json                 博弈、交互题、随机数据、文件头
├── math/
│   ├── number-theory.json    数论：gcd、质数、筛法、逆元、同余
│   ├── combinatorics.json    组合计数：组合数、卡特兰数、斯特林数
│   └── algebra.json          代数：快速幂、矩阵、多项式、线性基
├── data-structure/
│   ├── range.json            区间：树状数组、线段树、ST 表、珂朵莉树
│   ├── heap.json             堆、单调栈、单调队列
│   ├── disjoint-set.json     并查集（普通、带权、可撤销）
│   └── trie.json             字典树
└── graph/
    ├── tree.json             树：直径、重心、LCA、树链剖分、最小生成树
    ├── shortest-path.json    最短路
    └── connectivity.json     连通性：DFS/BFS、拓扑排序、强连通、割点桥、二分图
```

下面只列出一部分，完整内容直接看 `snippets/` 目录。

| 前缀 | 说明 |
| --- | --- |
| `cp` | 单测试用例基础模板（含 `input` / `inputSlice` / `print` / `pln` / `printf` / `dbg`） |
| `tt` | 多测试用例模板，自动读取组数并循环调用 `solve(i+1)` |
| `ttna` | 多测试用例模板，自动读取 `n` 与长度为 `n` 的切片 `a` |
| `cpf` / `ttf` | 与 `cp` / `tt` 用法完全相同的快速读入版：`input[int]()` 改为手写读入，100 万个整数约快 5 倍 |
| `pln` / `pf` | `pln(...)` 空格分隔打印并换行；`printf(...)` 格式化打印 |
| `in` / `in2` / `in3` / `ina` / `ingrid` | 读取一个、两个、三个 int，长度为 n 的 int 切片，n 行字符串（棋盘） |
| `dsu` / `fenwick` / `segTree` | 并查集、树状数组（单点加 / 区间和）、线段树（区间加 / 区间和） |
| `minHeap` / `maxHeap` / `fheap` | int 最小堆、最大堆，以及支持任意类型和比较规则的泛型堆 |
| `monoStack` / `slidingWindow` | 单调栈（两侧第一个更小的元素）、固定长度滑动窗口最值 |
| `bfs` / `dijkstra` / `topo` / `graph` | 无权最短路、非负权最短路、拓扑排序、建邻接表 |
| `kmp` / `zFunc` / `stringHash` / `manacher` | KMP、Z-algorithm、随机底数字符串哈希、回文 |
| `pow` / `combMod` / `combPre` / `lucas` / `exgcd` / `sieve` / `modInt` | 快速幂、组合数取模（单次 / 预处理）、卢卡斯定理、扩展欧几里得、线性筛、自动取模整数 |
| `bsearch` / `bsearchF` / `ternary` | 整数二分答案、实数二分答案、三分 |
| `preSum` / `preSum2D` / `diff` / `discrete` / `submask` / `grid4` | 前缀和、二维前缀和、差分、离散化、子集枚举、网格四方向遍历 |
| `sort` / `sortFunc` / `sortIdx` / `nextPermutation` | 升序、自定义比较、按下标排序（带着其他数组一起动）、下一个排列 |
| `preXor` / `transpose` / `rotate90` / `sparseTable` | 前缀异或、矩阵转置、矩阵顺时针旋转 90°、ST 表（静态区间最值） |
| `isqrt` / `factorize` / `xorBasis` / `matPow` / `crt` / `ntt` | 整数平方根、质因数分解、线性基、矩阵快速幂、合并同余方程、多项式乘法 |
| `trie` / `minPeriod` | 字典树、最小循环节 |
| `bipartite` / `kruskal` / `lca` / `scc` | 二分图判定、最小生成树、最近公共祖先、强连通分量 |
| `lis` / `knap01` / `combinations` / `geom` | 最长上升子序列、0-1 背包、枚举组合、计算几何基础 |

其余片段（gcd / lcm、二分查找、方向数组、位运算、`lowerBound` 等）在 Go 文件里输入前缀即可看到补全提示，提示里写明了用法和需要额外 `import` 的包。

## 配置项

在 VS Code 设置里搜索 `@ext:funcdfs.gocph` 可以看到全部配置，每项都有说明。

| 配置 | 默认值 | 说明 |
| --- | --- | --- |
| `gocph.接题语言` | `Go` | 浏览器接题、新建 void 时生成 Go 还是 C++ 文件 |
| `gocph.C++编译器` | `""` | 留空自动选择（Windows / Linux 用 `g++`，Mac 用 `clang++`） |
| `gocph.C++编译参数` | `""` | 留空用当前系统的默认参数；填了就完全按填的来 |
| `gocph.C++预设` | `标准` | 「加 sanitizer」在 Linux / Mac 上额外加 `-fsanitize=address,undefined` |
| `gocph.Go运行方式` | `标准编译` | 下拉选择：标准编译 / 关闭优化和内联（`-gcflags "all=-N -l"`）/ 开启竞态检测（`-race`）/ 去掉调试信息（`-ldflags "-s -w"`）/ 自定义 |
| `gocph.Go编译参数` | `""` | 仅「自定义」时使用，写在 `go build` 之后的参数 |
| `gocph.Go命令` | `go` | 编译 Go 用的命令 |
| `gocph.超时时间` | `10000` | 单个用例运行超时（毫秒） |
| `gocph.C++格式化命令` | `""` | 留空自动查找 clang-format；填了就按填的命令格式化 C++（统一用内置的 clang-format 配置） |
| `gocph.忽略标准错误` | `true` | 打开时 stderr（如 `dbg` 输出）不影响判定；关掉后 stderr 非空判失败 |
| `gocph.编译成功时隐藏警告` | `true` | 编译成功时不弹出编译器警告 |
| `gocph.自动显示结果面板` | `true` | 打开题目文件时自动切到结果面板 |
| `gocph.自动折叠骨架` | `true` | 插入模板后自动折叠 `// #region main` |
| `gocph.Companion端口` | `27121` | Competitive Companion 监听端口 |

## 开发

```bash
cd extension
npm install
npm run watch      # 监听 src/ 增量构建到 dist/，然后在 VS Code 里按 F5 调试
npm run check      # 类型检查 + lint + 单元测试
npm run test:vscode # 在真实 VS Code（自动下载，独立实例，装有 golang.go）里验证 snippet 自动折叠
./package.sh       # 打包 gocph-<version>.vsix（加 --install 直接装进 VS Code）
```

源码分三层，依赖只能向下，由 eslint 的 `no-restricted-imports` 强制：

```
src/
├── extension.ts        组合根：创建各模块并接线
├── shared/             两端共用：领域类型 problem.ts、消息协议 protocol.ts（不依赖 vscode / node）
├── host/               扩展主进程
│   ├── panel/          侧边栏 Webview 宿主（HTML、消息收发与缓冲）与消息分发
│   ├── judge/          编译 → 运行 → 比对；compile / run / compare 是纯 Node 逻辑，session 负责推送结果
│   ├── problem/        题目文件格式：目录规则 layout、模板 template、main_test.go 读写 testFile、建题 create
│   ├── editor/         编辑器集成：跟随活动文件、最近文件、region 折叠、模板自动折叠、Alt+3 切换调试代码
│   ├── companion/      Competitive Companion 本地服务
│   ├── commands.ts     Alt+1 / Alt+2 / Alt+3
│   └── settings.ts     用户设置的类型化读取
└── webview/            React 结果面板：App 持有全部状态，components/ 只通过回调表达意图
```

题目数据只存在用例文件里，没有额外的 json：`main_test.go` 的头部注释是元数据、`Run(t, []Case{...}, main)` 是用例、末尾块注释是白板；`main_test.cpp` 同样的头部和白板，用例在 `std::vector<Case> cases = {...}` 里（见 `problem/cppTestFile.ts`）。C++ 的 `dbg` 在 `cpp/gocph-dbg.h`，编译参数在 `judge/cppFlags.ts`，预编译头在 `judge/cppPch.ts`，给 clang++ 用的 `bits/stdc++.h` 在 `cpp/include/`。

## 依赖

需要本机已安装 Go 工具链，且 `go` 命令在 `PATH` 中。

## 许可

GPL-3.0-or-later，见 [LICENSE](https://github.com/funcdfs/gocph/blob/main/extension/LICENSE)。
