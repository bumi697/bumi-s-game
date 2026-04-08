#include <windows.h>
#include "core/GameLoop.h"

// 优化后的正方形字体+窗口固定函数
void SetConsoleSquareFont() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // 1. 固定缓冲区和窗口大小，杜绝滚动条和绘制越界
    COORD bufferSize = { 120, 30 };
    SetConsoleScreenBufferSize(hOut, bufferSize);
    SMALL_RECT windowRect = { 0, 0, 119, 29 };
    SetConsoleWindowInfo(hOut, TRUE, &windowRect);

    // 2. 设置16x16正方形字体，新宋体完美适配中文+方块
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 16;
    cfi.dwFontSize.Y = 16;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;
    wcscpy_s(cfi.FaceName, L"NSimSun");

    SetCurrentConsoleFontEx(hOut, FALSE, &cfi);

    // 3. 禁止用户缩放窗口，避免比例变形
    HWND hWnd = GetConsoleWindow();
    SetWindowLong(hWnd, GWL_STYLE, GetWindowLong(hWnd, GWL_STYLE) & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME);
    SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
}

int main() {
    // 中文编码设置
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    // 先设置字体和窗口，再初始化游戏
    SetConsoleSquareFont();

    GameLoop game;
    game.run();
    return 0;
}