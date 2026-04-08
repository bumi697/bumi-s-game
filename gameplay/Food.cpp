#include "Food.h"
#include <cstdlib>
#include <ctime>

// 【严格匹配 RenderSystem 墙壁内部范围】
const int INNER_MIN_X = 1;   // 左墙内侧
const int INNER_MAX_X = 45;  // 右墙内侧
const int INNER_MIN_Y = 2;   // 上墙内侧
const int INNER_MAX_Y = 21;  // 下墙内侧

void Food::spawn(vector<pair<int, int>>& snakeBody) {
    bool onSnake;

    do {
        onSnake = false;
        // 随机生成在墙壁内部，和墙体完全配套
        x = INNER_MIN_X + rand() % (INNER_MAX_X - INNER_MIN_X + 1);
        y = INNER_MIN_Y + rand() % (INNER_MAX_Y - INNER_MIN_Y + 1);
        x = (x / 2) * 2; // 强制对齐到偶数
        // 避免生成在蛇身体上
        for (auto& p : snakeBody) {
            if (p.first == x && p.second == y) {
                onSnake = true;
                break;
            }
        }
    } while (onSnake);
}

int Food::getX() { return x; }
int Food::getY() { return y; }