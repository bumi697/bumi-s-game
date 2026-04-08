#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H

#include <windows.h>
#include "gameplay/Snake.h"
#include "gameplay/Food.h"

// ====================== 控制台颜色宏定义 ======================
#define COLOR_BLACK     0
#define COLOR_BLUE      1
#define COLOR_GREEN     2
#define COLOR_RED       4
#define COLOR_YELLOW    6
#define COLOR_WHITE     7
#define COLOR_INTENSITY 8

#define FG_RED          (COLOR_RED | COLOR_INTENSITY)
#define FG_GREEN        (COLOR_GREEN | COLOR_INTENSITY)
#define FG_BLUE         (COLOR_BLUE | COLOR_INTENSITY)
#define FG_YELLOW       (COLOR_YELLOW | COLOR_INTENSITY)
#define FG_WHITE        (COLOR_WHITE | COLOR_INTENSITY)
#define BG_BLACK        (COLOR_BLACK << 4)
#define COLOR_DEFAULT   (FG_WHITE | BG_BLACK)

class RenderSystem {
public:
    RenderSystem();
    ~RenderSystem();

    void clear();
    void drawWall();
    void drawSnake(Snake& snake);
    void drawFood(Food& food);
    void drawMenu();
    void drawPause();
    void drawGameOver(int score);
    void drawRightPanel(int score, int level); // 新增：右侧说明面板
    void show();

private:
    HANDLE hBuf1;
    HANDLE hBuf2;
    HANDLE hCurrentBuf;
    HANDLE hConsole;
    void HideCursor(HANDLE hBuf);
    void drawText(int x, int y, const char* text, WORD color = COLOR_DEFAULT);
};

#endif