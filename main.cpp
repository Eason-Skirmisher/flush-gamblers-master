#include "Game.hh"
#include "game.hh"

#ifdef _WIN32
    #include <windows.h>
#endif

int main()
{
    #ifdef _WIN32
        // 设置控制台为 UTF-8 编码
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
        
        // 设置控制台字体支持 Unicode
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleOutputCP(65001);
        
        // 改变控制台字体（可选，让显示更好看）
        system("chcp 65001 > nul");
    #endif
    Game game;
    game.run();
    return 0;
}