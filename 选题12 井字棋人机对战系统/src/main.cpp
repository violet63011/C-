// 高级语言程序设计综合实验  第 12 题  井字棋人机对战系统
// 在 Visual Studio 的 x64 本机工具命令提示符中，进入 src 目录后执行下列命令
// cl /std:c++17 /utf-8 /EHsc /W4 /O2 *.cpp /Fe:JingZiQi.exe
// 运行 JingZiQi.exe 进入菜单，或运行 JingZiQi.exe --check 执行自动测试。
#include "checks.h"
#include "console.h"
#include <string>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (argc == 2 && std::string(argv[1]) == "--check")
        return checks::run() ? 0 : 1;
    runConsole();
    return 0;
}
