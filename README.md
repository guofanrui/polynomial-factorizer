# Polynomial Factorizer

一个基于多项式最大公因式和 Yun 算法的多项式分解工具。

## 编译

需要支持 C++17 的编译器：

```bash
c++ -std=c++17 -O2 main.cpp -o polynomial-factorizer
```

## 运行

```bash
./polynomial-factorizer
```

程序先询问多项式次数，再按从高次项到常数项的顺序输入系数。

例如输入：

```text
3
1
0
-3
2
```

对应多项式：

```text
x^3 - 3x + 2
```

程序会输出该多项式与导数的最大公因式，以及按重数整理的分解结果：

```text
(x - 1)^2 (x + 2)
```

输入的次数不高于 19。程序会持续接收新的多项式，直到进程被关闭。
