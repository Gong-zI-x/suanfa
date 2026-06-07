# 算法设计与分析实验

本项目为《算法设计与分析》课程实验代码，使用 C 语言实现排序问题和 0-1 背包问题的多种算法，并在不同数据规模下测试算法运行结果、比较次数或运行时间。

## 一、实验环境

- 操作系统：Windows
- 开发工具：VS Code
- 编程语言：C 语言
- 编译器：MinGW-w64 GCC
- 终端环境：PowerShell

编译前需确保 `gcc` 已加入环境变量。

## 二、项目文件结构

```text
suanfa/
├── README.md
├── sort_experiment.c              # 排序实验顶层文件
├── bubble_sort.c                  # 冒泡排序
├── merge_sort.c                   # 合并排序
├── quick_sort.c                   # 快速排序
├── sort_output.txt                # 排序实验输出结果
├── 排序实验结果.docx              # 排序实验 Word 结果文档
│
├── knapsack_experiment.c          # 0-1 背包实验顶层文件
├── knapsack_bruteforce.c          # 0-1 背包蛮力法
├── knapsack_dynamic.c             # 0-1 背包动态规划法
├── knapsack_greedy.c              # 0-1 背包贪心法
├── knapsack_backtracking.c        # 0-1 背包回溯法
├── knapsack_output.txt            # 0-1 背包完整输出结果
├── knapsack_summary.txt           # 0-1 背包汇总结果
└── 0-1背包实验结果.docx           # 0-1 背包 Word 结果文档
```

## 三、排序问题实验

### 1. 实现算法

排序实验实现了以下三种算法：

1. 冒泡排序
2. 合并排序
3. 快速排序

排序算法分别位于：

- `bubble_sort.c`
- `merge_sort.c`
- `quick_sort.c`

顶层实验文件为：

- `sort_experiment.c`

顶层文件通过 `#include` 引用三个排序算法文件。

### 2. 数据规模

排序实验在顶层文件中固定写入以下数据规模：

```text
10, 100, 1000, 2000, 5000, 10000, 100000
```

程序会自动生成随机数组，并对每个数据规模分别运行排序算法。

### 3. 输出内容

排序实验输出内容包括：

- 当前数据规模
- 输入数据样例
- 输出数据样例
- 比较次数
- 运行时间
- 排序正确性
- 合并排序和快速排序的递归子问题规模记录

对于 `n=100000` 的数据规模，冒泡排序默认跳过，避免运行时间过长。

### 4. 编译运行

```powershell
gcc -std=c11 -Wall -Wextra -O2 sort_experiment.c -o sort_experiment.exe
.\sort_experiment.exe
```

如需保存输出：

```powershell
.\sort_experiment.exe > sort_output.txt
```

## 四、0-1 背包问题实验

### 1. 实现算法

0-1 背包实验实现了以下四种算法：

1. 蛮力法
2. 动态规划法
3. 贪心法
4. 回溯法

算法文件分别为：

- `knapsack_bruteforce.c`
- `knapsack_dynamic.c`
- `knapsack_greedy.c`
- `knapsack_backtracking.c`

顶层实验文件为：

- `knapsack_experiment.c`

顶层文件通过 `#include` 引用四个算法文件。

### 2. 数据规模

0-1 背包实验在顶层文件中固定写入以下物品数量：

```text
1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000,
9000, 10000, 20000, 40000, 80000, 160000, 320000
```

背包容量为：

```text
10000, 100000, 1000000
```

因此一共有：

```text
15 × 3 = 45 组数据集
```

每个物品的数据随机生成：

- 重量：`1~100`
- 价值：`100~1000`，保留两位小数

### 3. 输出内容

每组数据集输出内容包括：

- 当前物品数量 `n`
- 当前背包容量 `C`
- 物品样例
- 各算法运行状态
- 总价值
- 总重量
- 选择物品数量
- 运行时间
- 选择物品样例

### 4. 算法运行限制说明

由于部分算法在大规模输入下不可直接运行，程序中设置了自动跳过机制：

- 蛮力法需要枚举 `2^n` 种状态，`n > 24` 时自动跳过。
- 回溯法搜索空间过大，`n > 28` 时自动跳过。
- 动态规划法需要建立 `n × C` 规模的表，当表规模超过限制时自动跳过，避免内存溢出。
- 贪心法可以运行全部数据规模，但贪心法不保证得到 0-1 背包问题的全局最优解。

### 5. 编译运行

```powershell
gcc -std=c11 -Wall -Wextra -O2 knapsack_experiment.c -o knapsack_experiment.exe
.\knapsack_experiment.exe
```

如需保存完整输出：

```powershell
.\knapsack_experiment.exe > knapsack_output.txt
```

如需保存汇总结果：

```powershell
.\knapsack_experiment.exe | Where-Object { $_ -match '^当前数据集' -or $_ -match '^数据集 n=' } > knapsack_summary.txt
```

## 五、实验结果文档

项目中已生成两个 Word 结果文档：

- `排序实验结果.docx`
- `0-1背包实验结果.docx`

其中包含实验环境、数据规模、运行结果和简要分析。

## 六、实验结论简述

### 排序问题

冒泡排序的比较次数随输入规模增长非常快，符合 `O(n^2)` 的时间复杂度特征。合并排序和快速排序的比较次数增长较慢，整体符合 `O(n log n)` 的增长趋势，在大规模数据下优势明显。

### 0-1 背包问题

蛮力法和回溯法在大规模输入下搜索空间急剧膨胀，难以直接运行。动态规划法可以获得较优结果，但受 `n × C` 表规模限制，内存占用较大。贪心法运行速度最快，可以处理全部数据规模，但通常只能作为近似解。

## 七、注意事项

1. 运行程序前请确认 MinGW-w64 GCC 已正确安装。
2. 若终端或输出文件出现中文乱码，可在 PowerShell 中设置 UTF-8 输出编码。
3. 大规模数据运行时，程序会自动跳过不适合直接运行的算法，避免卡死或内存溢出。
4. 每次运行都会重新生成随机数据，因此不同运行之间的具体数值可能不同。
