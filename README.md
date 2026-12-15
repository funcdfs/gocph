<<<<<<< HEAD
![alt text](image.png)



记录一下需要后续跟进的东西。


编译错误不要占据鼠标指针。 根据那个 CPH 来改。 例如编译错误之后。 ctrl J。 可以把编译错误的那个面板收起来。 
然后用户本身还在编辑器中， 而不是直接中断掉我的鼠标指针到那个编译错误的面板上。 

C++ format 的 style ， 默认都用我的 clang format 的那一串配置文件。 直接覆盖掉默认的 ctrl shift + F。 

还有 pln 不太好用。 pln 回车，应该直接出现一个 println("{}", $0); 这种东西。 

优化我的语法片段。 
=======
# gocph

![GoCPH 结果面板](image.png)

一套用 Go / C++ 打算法竞赛的工具：一个 VS Code 插件，外加 166 条 Go 竞赛代码片段和 178 条 C++ 片段，以及两种语言的主模板。

它管三件事：把题目接进本地、用样例跑你的代码、让你写题时少敲键盘。打开 `.go` 文件就按 Go 处理，打开 `.cpp` 文件就按 C++ 处理，两种语言共用同一个结果面板和目录结构。

## 它能做什么

- **一键跑样例**：编译并逐个运行 `main.go`，面板里直接看到每个用例是通过、答案错误、超时，还是运行出错，以及各自的耗时。
- **结果面板**：侧边栏展示每个用例的输入、期望输出和实际输出，可以就地修改用例后重跑；点题目名会在浏览器里打开原题。
- **浏览器接题**：装上 [Competitive Companion](https://github.com/jmerle/competitive-companion) 后，在题目页面点一下，题目目录、`main.go` 和带样例的 `main_test.go` 就自动建好。
- **漏读提醒**：代码没有把输入读完时，面板会告诉你还剩哪些数据没读；读不到值时程序立刻停下，告诉你是读第几个值时失败的。
- **调试输出**：模板自带 `dbg(...)`，带行号、变量名和颜色，颜色跟随 VS Code 主题。`Alt+3` 一键注释 / 取消注释所有调试代码，提交前按一下。
- **代码片段**：五个主模板和 161 条算法与技巧片段，覆盖动态规划、图论、数据结构、数论、字符串、几何等常用写法。 C++ 另有 178 条同名片段（同一个算法前缀和 Go 一样），每条都带测试，真实编译运行过。
- **骨架自动折叠**：插入模板后，读写输入输出的那一大段会自动折起来，屏幕上只留下你写代码的 `solve()`。

## 快速开始

1. 到 [Releases](https://github.com/funcdfs/gocph/releases) 下载最新的 `gocph-<版本号>.vsix`，然后安装：

   ```bash
   code --install-extension gocph-3.7.0.vsix
   ```

2. 用 VS Code 打开本仓库作为工作区。题目要放在 `cf/`、`atcoder/`、`acwing/`、`luogu/`、`nowcoder/`、`others/`、`void/` 这几个目录下，插件才会把它当成一道题；测试文件依赖仓库里的 `tool/testutil`，所以题目需要留在这个仓库里。

3. 在题目的 `main.go` 里输入 `tt` 并回车，得到一个多组数据的模板；样例粘贴到侧边栏的 GoCPH 面板里。

4. 按 `Alt+1` 运行全部样例。

| 快捷键 | 作用 |
| --- | --- |
| `Alt+1` | 运行所有样例 |
| `Alt+2` | 停止运行 |
| `Alt+3` | 注释 / 取消注释所有 `dbg` 调试代码 |

## 用 C++ 写题

1. 装一个 C++ 编译器。Windows 推荐 `winget install BrechtSanders.WinLibs.POSIX.UCRT`（装完不用重启 VS Code，插件会自己找到）；Linux 用系统的 `g++`；Mac 用 Xcode 自带的 `clang++`。
2. 在设置里把「接题语言」改成 `C++`，之后浏览器接题、新建 void 题目都会生成 `main.cpp` 和 `main_test.cpp`。
3. 在 `main.cpp` 里输入 `cp`（单组）、`tt`（多组）或 `ttna`（多组并先读入 n 和数组 a）。
4. `dbg(a, b[i], g)` 打印行号、表达式和值，支持各种容器、`pair`、`tuple`、`__int128` 等，二维数组一行一行显示；`eprintln("{}", x)` 按 `std::format` 写法打印。这些都由插件在本地编译时自动提供，代码里不用写 `#include` 或 `#ifdef LOCAL`。提交前按 `Alt+3` 把它们注释掉。
5. 读不到值时（输入读完了、或者类型对不上），程序会先输出已有内容，再提示「读取失败」并停下。

默认编译参数以 tourist 的参数为基础（`-std=c++2b -O2`、全套警告、`-D_GLIBCXX_DEBUG` 检查越界），Windows 额外设置 512MB 栈，Linux 运行前 `ulimit -s unlimited`。想改的话在设置「C++编译参数」里填。`main_test.cpp` 本身是合法的 C++，用例写成一对对原始字符串，可以在面板里改，也可以直接手动改。 第一次编译 C++ 时插件会把 `<bits/stdc++.h>` 和 `dbg.h` 预编译一次（几秒），之后每次编译快一倍多；Mac 的 clang++ 没有 `<bits/stdc++.h>`，插件自带一份，模板直接能用。 旧代码里的 `#ifdef LOCAL` / `#include <algo/dbg.h>` 也照常能用：插件编译时会加 `-DLOCAL`，并自带一个 `algo/dbg.h` 转到插件的 dbg；提交到评测机时没有 `LOCAL`，走你模板里的空定义。

## 补全与 Tab 的行为

这些设置由插件提供默认值，安装后只对 Go 和 C++ 文件生效，不需要手动配置。

- **Tab 不选片段**：补全列表弹出时，按 Tab 只做缩进，打字不被打断。
- **回车采用**：想用列表里选中的那一项，按回车；不做选择时，默认选中的是第一项。
- **片段排在最前**：输入前缀后，插件的片段排在补全列表最上面，其次是关键字等其他候选。
- **上下键选择**：用上下键在列表里移动，左右键保持 VS Code 默认的翻页。
- **Tab 跳转**：插入片段后，按 Tab 依次跳到每个可以修改的位置，最后停在该接着写代码的地方。

## 片段库

片段按类别分层放在 `extension/snippets/` 下，每个类别一个文件，分别维护。

```
extension/snippets/
├── templates.json            模板：cp / cpf / tt / ttf / ttna
├── io.json                   读入与输出
├── basic.json                排序、查找、前缀和、位运算等基本操作
├── dp.json                   动态规划与背包
├── string.json               字符串
├── geometry.json             计算几何
├── misc.json                 博弈、交互题、随机数据、文件头
├── math/
│   ├── number-theory.json    数论
│   ├── combinatorics.json    组合计数
│   └── algebra.json          快速幂、矩阵、多项式、线性基
├── data-structure/
│   ├── range.json            树状数组、线段树、ST 表、珂朵莉树
│   ├── heap.json             堆、单调栈、单调队列
│   ├── disjoint-set.json     并查集
│   └── trie.json             字典树
└── graph/
    ├── tree.json             树
    ├── shortest-path.json    最短路
    └── connectivity.json     连通性
```

每个片段的说明都写在补全列表里：先说它是做什么的，再说怎么用。完整的片段清单和插件的配置项见 [extension/README.md](extension/README.md)。

## 仓库结构

| 路径 | 内容 |
| --- | --- |
| `extension/` | VS Code 插件的源码、片段库和测试 |
| `tool/testutil` | 本地测试框架，题目目录下的 `main_test.go` 用它来跑样例 |
| `cf/`、`atcoder/`、`leetcode/` | 题目和解法 |

## 开发

```bash
cd extension
npm install
npm run check       # 类型检查、lint、单元测试
npm run build       # 构建到 dist/
npm run test:vscode # 在真实的 VS Code 里跑集成测试
./package.sh        # 打包 gocph-<版本号>.vsix
```

片段文件由 `go test ./extension/test/...` 检查，保证每个片段展开后是合法的 Go 代码。 C++ 片段的源文件在 `extension/snippets/cpp-src/`（片段正文 + assert 测试），改完运行 `npm run gen:cpp` 生成 JSON，`npm test` 会把每个片段放进 cp 模板编译运行。

## 许可证

[GPL-3.0-or-later](extension/LICENSE)
>>>>>>> fcfaa1ff93043470ef8f828e8c61a52f094c2bc8
