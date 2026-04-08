#include "RenderSystem.h"
#include <cstring>
#include <windows.h>
#include <cstdio>

using namespace std;

// 全角字符占2个宽度，右边界设为偶数，避免错位
const int WALL_LEFT = 0;
const int WALL_TOP = 1;
const int WALL_RIGHT = 46;
const int WALL_BOTTOM = 22;

RenderSystem::RenderSystem() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    hBuf1 = CreateConsoleScreenBuffer(
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL,
        CONSOLE_TEXTMODE_BUFFER,
        NULL
    );
    hBuf2 = CreateConsoleScreenBuffer(
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL,
        CONSOLE_TEXTMODE_BUFFER,
        NULL
    );

    HideCursor(hBuf1);
    HideCursor(hBuf2);
    SetConsoleActiveScreenBuffer(hBuf1);
    hCurrentBuf = hBuf2;
}

RenderSystem::~RenderSystem() {
    CloseHandle(hBuf1);
    CloseHandle(hBuf2);
}

void RenderSystem::clear() {
    COORD pos = { 0, 0 };
    DWORD length;
    // 扩大清屏范围到120列*30行，完全覆盖画面所有区域
    FillConsoleOutputCharacter(hCurrentBuf, ' ', 120 * 30, pos, &length);
    FillConsoleOutputAttribute(hCurrentBuf, 7, 120 * 30, pos, &length);
}

// ====================== 黄色方块墙 ======================
void RenderSystem::drawWall() {
    // 全角方块■，宽高比1:1，完美适配中文控制台
    const char* WALL_CHAR = "■";
    WORD WALL_COLOR = FG_YELLOW | BG_BLACK;

    // 上下墙：全角字符占2个宽度，x每次+2，避免重叠
    for (int x = WALL_LEFT; x <= WALL_RIGHT; x += 2) {
        drawText(x, WALL_TOP, WALL_CHAR, WALL_COLOR);
        drawText(x, WALL_BOTTOM, WALL_CHAR, WALL_COLOR);
    }
    // 左右墙：y每次+1，全角字符高度和行高完全匹配
    for (int y = WALL_TOP; y <= WALL_BOTTOM; y++) {
        drawText(WALL_LEFT, y, WALL_CHAR, WALL_COLOR);
        drawText(WALL_RIGHT, y, WALL_CHAR, WALL_COLOR);
    }
}

void RenderSystem::HideCursor(HANDLE hBuf) {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(hBuf, &info);
}

void RenderSystem::drawSnake(Snake& snake) {
    auto body = snake.getBody();
    if (body.empty()) return;

    // 蛇头：全角蓝色实心圆
    auto head = body[0];
    drawText(head.first, head.second, "●", FG_BLUE | BG_BLACK);

    // 蛇身：全角绿色空心圆
    for (int i = 1; i < body.size(); i++) {
        auto p = body[i];
        drawText(p.first, p.second, "○", FG_GREEN | BG_BLACK);
    }
}

void RenderSystem::drawFood(Food& food) {
    int x = food.getX();
    int y = food.getY();
    drawText(x, y, "★", FG_RED | BG_BLACK);
}

void RenderSystem::drawMenu() {
    COORD pos = { 15, 5 };
    const char* title = "===== SNAKE GAME =====";
    SetConsoleCursorPosition(hCurrentBuf, pos);
    WriteConsoleA(hCurrentBuf, title, strlen(title), NULL, NULL);

    pos.Y = 6;
    const char* tip1 = "Press ENTER to start";
    SetConsoleCursorPosition(hCurrentBuf, pos);
    WriteConsoleA(hCurrentBuf, tip1, strlen(tip1), NULL, NULL);

    pos.Y = 7;
    const char* tip2 = "ESC to Pause / Resume";
    SetConsoleCursorPosition(hCurrentBuf, pos);
    WriteConsoleA(hCurrentBuf, tip2, strlen(tip2), NULL, NULL);
}

void RenderSystem::drawPause() {
    COORD pos = { 15, 5 };
    const char* title = "===== PAUSED =====";
    SetConsoleCursorPosition(hCurrentBuf, pos);
    WriteConsoleA(hCurrentBuf, title, strlen(title), NULL, NULL);

    pos.Y = 6;
    const char* tip = "Press ESC to continue";
    SetConsoleCursorPosition(hCurrentBuf, pos);
    WriteConsoleA(hCurrentBuf, tip, strlen(tip), NULL, NULL);
}

void RenderSystem::drawGameOver(int score) {
    COORD pos = { 15, 5 };
    const char* title = "===== GAME OVER =====";
    SetConsoleCursorPosition(hCurrentBuf, pos);
    WriteConsoleA(hCurrentBuf, title, strlen(title), NULL, NULL);

    pos.Y = 6;
    char buf[30];
    snprintf(buf, sizeof(buf), "Final Score: %d", score);
    SetConsoleCursorPosition(hCurrentBuf, pos);
    WriteConsoleA(hCurrentBuf, buf, strlen(buf), NULL, NULL);

    pos.Y = 7;
    const char* tip = "R = Restart | Q = Quit";
    SetConsoleCursorPosition(hCurrentBuf, pos);
    WriteConsoleA(hCurrentBuf, tip, strlen(tip), NULL, NULL);
}

// ====================== 右侧固定说明面板 ======================
void RenderSystem::drawRightPanel(int score, int level) {
    const int PANEL_X = 50;

    drawText(PANEL_X, 2, "□ 游戏说明:", FG_WHITE);
    drawText(PANEL_X+2, 3, "A. 蛇身自撞，游戏结束", FG_WHITE);
    drawText(PANEL_X+2, 4, "B. 蛇可穿墙", FG_WHITE);

    drawText(PANEL_X, 6, "□ 操作说明:", FG_WHITE);
    drawText(PANEL_X+2, 7, "□ 舞台切换：回车键", FG_WHITE);
    drawText(PANEL_X+2, 8, "□ 向左移动：← A", FG_WHITE);
    drawText(PANEL_X+2, 9, "□ 向右移动：→ D", FG_WHITE);
    drawText(PANEL_X+2, 10, "□ 向下移动：↓ S", FG_WHITE);
    drawText(PANEL_X+2, 11, "□ 向上移动：↑ W", FG_WHITE);
    drawText(PANEL_X+2, 12, "□ 开始游戏：任意方向键", FG_WHITE);
    drawText(PANEL_X+2, 13, "□ 暂停游戏：Space键", FG_WHITE);
    drawText(PANEL_X+2, 14, "□ 退出游戏：x键退出", FG_WHITE);

    drawText(PANEL_X, 16, "□ 作者：杭电数媒 24280303林静雯", FG_WHITE);

    char levelBuf[30];
    snprintf(levelBuf, sizeof(levelBuf), "☆ 当前难度：%d 级", level);
    drawText(PANEL_X, 17, levelBuf, FG_WHITE);

    char scoreBuf[30];
    snprintf(scoreBuf, sizeof(scoreBuf), "● 当前积分：%d", score);
    drawText(PANEL_X, 18, scoreBuf, FG_RED);
}

void RenderSystem::show() {
    SetConsoleActiveScreenBuffer(hCurrentBuf);
    if (hCurrentBuf == hBuf1) {
        hCurrentBuf = hBuf2;
    } else {
        hCurrentBuf = hBuf1;
    }
}

// ====================== 通用带颜色文字绘制 ======================
void RenderSystem::drawText(int x, int y, const char* text, WORD color) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hCurrentBuf, pos);
    SetConsoleTextAttribute(hCurrentBuf, color);
    WriteConsoleA(hCurrentBuf, text, strlen(text), NULL, NULL);
    SetConsoleTextAttribute(hCurrentBuf, COLOR_DEFAULT);
}