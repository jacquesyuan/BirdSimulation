# BirdSimulation

用 C++ 和 MiniFB 逐步实现的 CPU 二维鸟群模拟练习。

目前已完成窗口创建、像素缓冲区、单点向右移动和横向越界回到左侧。分离、对齐、聚合规则尚未实现。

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
    .\build\helloworld.exe

VS Code 打开整个项目文件夹后，也可以按 Ctrl+Shift+B 编译。
修改代码后，需要保存、关闭旧程序、重新编译并运行。

MiniFB 项目地址为 https://github.com/emoon/minifb 。

## 后续练习

1. 多点与边界
2. 分离规则
3. 对齐与聚合
4. 调参与代码整理

编译产物和本机 IntelliSense 路径配置不会提交。
