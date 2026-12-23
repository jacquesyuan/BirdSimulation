# BirdSimulation

用 C++ 和 MiniFB 逐步实现的 CPU 二维鸟群模拟练习。

目前已完成 30 只鸟的创建、运动、四边穿越与绘制，分离规则和速度限制已接入动画。对齐与聚合计算函数已完成并通过独立数值验证，尚未接入动画。每帧先复制旧状态，所有鸟读取同一份旧数据，再写入新速度并统一更新位置。

源码入口为 main.cpp，构建脚本为 build.cmd。

## 开发环境

- Windows
- Visual Studio 2022 Community，安装 C++ 桌面开发工具
- MiniFB 的头文件及 x64 Release 静态库
- 可选使用 VS Code 和 C/C++ 扩展

## 编译与运行

当前 build.cmd 使用本机路径：

- MSVC 环境脚本位于 C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat
- MiniFB 位于 C:\CodingProgram\minifb-master
- MiniFB 静态库位于该目录的 build\Release\minifb.lib

其他电脑需要先安装并构建 MiniFB，然后按实际安装位置修改 build.cmd。

在项目目录的 PowerShell 中执行：

    .\build.cmd
    .\build\BirdSimulation.exe

VS Code 打开整个项目文件夹后，也可以按 Ctrl+Shift+B 编译。
修改代码后，需要保存、关闭旧程序、重新编译并运行。

MiniFB 项目地址为 https://github.com/emoon/minifb 。

## 后续练习

1. 将对齐与聚合接入每帧更新
2. 验证组合规则并调整参数
3. 整理说明与演示

编译产物和本机 IntelliSense 路径配置不会提交。

## 文件组织

| 文件 | 职责 |
|---|---|
| main.cpp | 初始化鸟群、创建窗口、组织每帧更新与绘制 |
| boid.h | 定义 Boid 和 Vec2 数据类型 |
| simulation.h | 声明边界、距离、邻居计数、三条规则和限速函数 |
| simulation.cpp | 实现这些模拟函数 |
| renderer.h | 声明绘制函数 |
| renderer.cpp | 实现像素坐标转换与画点 |
| build.cmd | 编译并链接三个 cpp 文件 |
| LEARNING.md | 持续更新的学习记录 |

头文件中的函数声明说明如何调用，cpp 中的函数定义提供具体实现。
本项目的头文件使用 #pragma once，防止同一头文件在一次编译中重复展开。
新增 cpp 文件后，需要把它加入 build.cmd 的编译列表。
