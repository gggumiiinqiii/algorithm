# 项目长期笔记

## 环境与约定
- 工作区是算法刷题仓库（JS/TS 为主），C/C++ 练习代码放 `cprogram/`。
- C++ 编译器是 Dev-C++ 自带的 MinGW g++ 4.9.2（TDM64-1），版本较老，避免依赖较新的 C++ 标准特性。
- Windows 控制台是 GBK 代码页：中文输出的程序需要 `-finput-charset=UTF-8 -fexec-charset=GBK`（见 `cprogram/readme.sh`）。新写的控制台程序优先用**纯 ASCII 屏幕输出 + 中文注释**，可以完全绕开乱码问题。
- 从 `add.cpp` 看，用户偏初学风格：注释详细、结构直观、要能直接编译双击运行。给 C++ 代码时保持这个风格。
- 注意：g++ 的 `#include "路径"` 里若含中文目录名会报 No such file，需用纯 ASCII 路径或相对路径。
