# ICPC / ACM C++17 算法模板库

面向 ICPC / CCPC 区域赛与邀请赛的 C++17 算法模板集合，覆盖 **9 大板块共 74 个核心算法模板** 及日常刷题启动模板。

## 设计特点

- **简洁易读，兼顾竞赛效率与工程底线**：保留竞赛刷题直观、紧凑、低常数的代码风格，同时**不使用 `#include <bits/stdc++.h>`**、**不使用 `using namespace std;`**、**不使用 `#define int long long` 等高危宏**，全部按需包含标准头文件并显式使用 `std::`。
- **边界严谨与防 Hack 优化**：覆盖 `__int128` 防溢出、`SplitMix64` 防 Hack 哈希、双模随机底数字符串哈希、Dinic 炸点优化、Primal-Dual 防卡 SPFA 费用流、点分治重心子树修正、CDQ 分治精准撤销、计算几何精确极角排序等实战细节。
- **编译与对拍验证**：全部模板均在 `g++ -std=c++17 -O2 -Wall -Wextra` 下 **0 错误、0 警告** 通过编译，核心数据结构、图论、数论、字符串与计算几何模块均经过随机对拍或单元测试验证。

---

## 目录总览

| 板块 | 目录 | 模板数 | 核心内容 |
| :--- | :--- | :---: | :--- |
| 基础算法 | `algorithm/基础算法/` | 4 | 二分/三分、归并排序与逆序对、压 9 位带符号高精度、`fread` 快读 / 离散化 / `__int128` IO / 二维差分 |
| 数据结构 | `algorithm/数据结构/` | 12 | 并查集（普通/带权/可撤销）、ST 表、树状数组（含 `kth` 二分）、线段树（加乘/树上二分）、李超线段树、主席树、FHQ Treap（权值/区间翻转）、CDQ 分治、普通/回滚/树上莫队、防 Hack 哈希表 |
| 数论 | `algorithm/数论/` | 13 | GCD/安全 LCM/快速幂/光速乘、矩阵快速幂、exgcd 与四大求逆元、CRT/exCRT、线性筛与积性函数、莫比乌斯反演与数论分块、组合数与 Lucas、Miller-Rabin & Pollard-Rho、高斯消元（浮点/素数模/异或 bitset/任意模行列式）、线性基与前缀线性基、FFT、NTT、BSGS/exBSGS |
| 字符串算法 | `algorithm/字符串算法/` | 8 | 双模随机底数哈希、KMP、Z 函数与扩展 KMP、Manacher（含 $O(1)$ 判回文）、Trie 与 01-Trie、AC 自动机（逆 BFS 序聚合）、后缀数组（SA + ST 表 LCP）、后缀自动机（SAM） |
| 图论 | `algorithm/图论/` | 14 | Dijkstra（堆优化/稠密图）、SPFA 判负环与差分约束、Bellman-Ford、Floyd（含无向图最小环与 bitset 传递闭包）、Kruskal、Prim、Tarjan（SCC/割点/桥/点双/边双）、2-SAT、拓扑排序、欧拉路径（Hierholzer）、二分图染色、匈牙利算法、Dinic 最大流、费用流（Dinic-SPFA + Primal-Dual） |
| 树形算法 | `algorithm/树形算法/` | 9 | 树的直径与重心、LCA（DFS 序 $O(1)$ ST 表 + 倍增）、树上差分、树形 DP / 上下界优化树上背包 / 换根 DP、树链剖分（HLD）、DSU on Tree（DFS 序线性扫描）、点分治、基环树 DP、虚树（二次排序建树） |
| 动态规划 | `algorithm/动态规划/` | 5 | 背包 DP（01/完全/二进制与单调队列多重背包/分组）、线形与环形区间 DP、通用记忆化数位 DP、状压 DP 与 SOS DP、斜率优化 DP（单调队列 + 凸包二分） |
| 博弈论 | `algorithm/博弈论/` | 1 | SG 函数（$O(V+E)$ 无栈爆版）与经典组合博弈结论速查（Nim / Anti-Nim / Bash / Wythoff / 阶梯 Nim / 树上删边） |
| 计算几何 | `algorithm/计算几何/` | 8 | 二维点线面基础与精确极角排序、多边形面积/重心/内外判定（任意与凸包二分）/直线切凸包、Andrew 凸包与旋转卡壳（直径/宽度/最小外接矩形）与闵可夫斯基和、半平面交、圆全家桶（交点/切线/公切线/圆圆交与圆多边形交面积）、Welzl 最小圆覆盖与平面最近点对、扫描线矩形面积并与自适应辛普森积分、三维几何基础与球面距离 |
| 启动模板 | `algorithm/other/` | 2 | 日常刷题启动模板 `启动.cpp` 与调试模板 `debug.cpp` |

---

## 详细模板清单

<details>
<summary>点击展开全部 74 个算法模板列表</summary>

### 基础算法（4）
- `algorithm/基础算法/二分与三分查找.cpp`
- `algorithm/基础算法/常用技巧与快读.cpp`
- `algorithm/基础算法/归并排序与逆序对.cpp`
- `algorithm/基础算法/高精度算法.cpp`

### 数据结构（12）
- `algorithm/数据结构/CDQ分治.cpp`
- `algorithm/数据结构/DSU(并查集).cpp`
- `algorithm/数据结构/ST表(稀疏表).cpp`
- `algorithm/数据结构/可持久化线段树(主席树).cpp`
- `algorithm/数据结构/哈希表(防Hack).cpp`
- `algorithm/数据结构/回滚莫队.cpp`
- `algorithm/数据结构/平衡树(FHQ Treap).cpp`
- `algorithm/数据结构/李超线段树.cpp`
- `algorithm/数据结构/树上莫队.cpp`
- `algorithm/数据结构/树状数组(Fenwick).cpp`
- `algorithm/数据结构/线段树.cpp`
- `algorithm/数据结构/莫队算法.cpp`

### 数论（13）
- `algorithm/数论/BSGS(离散对数).cpp`
- `algorithm/数论/FFT快速傅里叶变换.cpp`
- `algorithm/数论/Miller-Rabin与Pollard-Rho.cpp`
- `algorithm/数论/NTT多项式卷积.cpp`
- `algorithm/数论/中国剩余定理(CRT与exCRT).cpp`
- `algorithm/数论/基础数论(GCD与快速幂与光速乘).cpp`
- `algorithm/数论/扩展欧几里得与逆元.cpp`
- `algorithm/数论/矩阵快速幂.cpp`
- `algorithm/数论/线性基.cpp`
- `algorithm/数论/线性筛与积性函数.cpp`
- `algorithm/数论/组合数与Lucas定理.cpp`
- `algorithm/数论/莫比乌斯反演与数论分块.cpp`
- `algorithm/数论/高斯消元与行列式.cpp`

### 字符串算法（8）
- `algorithm/字符串算法/AC自动机.cpp`
- `algorithm/字符串算法/KMP.cpp`
- `algorithm/字符串算法/Z函数(Z-Algorithm).cpp`
- `algorithm/字符串算法/后缀数组(SA).cpp`
- `algorithm/字符串算法/后缀自动机(SAM).cpp`
- `algorithm/字符串算法/字典树(Trie与01-Trie).cpp`
- `algorithm/字符串算法/字符串哈希(双哈希).cpp`
- `algorithm/字符串算法/马拉车(Manacher).cpp`

### 图论（14）
- `algorithm/图论/(二分图)匈牙利算法.cpp`
- `algorithm/图论/(二分图)染色判定.cpp`
- `algorithm/图论/(图论基础)拓扑排序.cpp`
- `algorithm/图论/(图论基础)欧拉路径(Hierholzer).cpp`
- `algorithm/图论/(最短路)Bellman-Ford.cpp`
- `algorithm/图论/(最短路)Dijkstra.cpp`
- `algorithm/图论/(最短路)Floyd.cpp`
- `algorithm/图论/(最短路)SPFA与差分约束.cpp`
- `algorithm/图论/(生成树)Kruskal.cpp`
- `algorithm/图论/(生成树)Prim.cpp`
- `algorithm/图论/(网络流)Dinic.cpp`
- `algorithm/图论/(网络流)费用流.cpp`
- `algorithm/图论/(连通性)2-SAT.cpp`
- `algorithm/图论/(连通性)Tarjan.cpp`

### 树形算法（9）
- `algorithm/树形算法/DSU_on_Tree(树上启发式合并).cpp`
- `algorithm/树形算法/LCA(倍增与DFS序ST表).cpp`
- `algorithm/树形算法/基环树DP.cpp`
- `algorithm/树形算法/树上差分.cpp`
- `algorithm/树形算法/树形DP与换根DP.cpp`
- `algorithm/树形算法/树的直径与重心.cpp`
- `algorithm/树形算法/树链剖分(HLD).cpp`
- `algorithm/树形算法/点分治.cpp`
- `algorithm/树形算法/虚树.cpp`

### 动态规划（5）
- `algorithm/动态规划/区间DP.cpp`
- `algorithm/动态规划/数位DP.cpp`
- `algorithm/动态规划/斜率优化DP.cpp`
- `algorithm/动态规划/状压DP与SOS_DP.cpp`
- `algorithm/动态规划/背包DP.cpp`

### 博弈论（1）
- `algorithm/博弈论/博弈论与SG函数.cpp`

### 计算几何（8）
- `algorithm/计算几何/01_二维几何基础(点线面).cpp`
- `algorithm/计算几何/02_多边形与点在多边形内.cpp`
- `algorithm/计算几何/03_凸包与旋转卡壳.cpp`
- `algorithm/计算几何/04_半平面交.cpp`
- `algorithm/计算几何/05_圆相关计算.cpp`
- `algorithm/计算几何/06_最小圆覆盖与平面最近点对.cpp`
- `algorithm/计算几何/07_扫描线与自适应辛普森.cpp`
- `algorithm/计算几何/08_三维几何基础.cpp`

</details>

---

## 环境要求与编译示例

- 编译器：支持 **C++17** 及以上标准的 GCC（推荐 64 位环境以支持 `__int128_t`）。
- 推荐编译命令：

```bash
g++ -std=c++17 -O2 -Wall -Wextra <template.cpp> -o main
```

每个 `.cpp` 文件均为独立可编译的完整源码，内置核心算法实现及经典模板题 `main()` 示例，可直接阅读、测试或抽取其中的结构体/函数复用。

---

## License

本项目采用 [MIT License](LICENSE) 开源。
