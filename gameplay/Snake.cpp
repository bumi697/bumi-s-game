#include "Snake.h"

// ====================== 【变更1】统一边界常量，和 RenderSystem 完全对齐 ======================
// 墙体坐标：WALL_LEFT=0, WALL_TOP=1, WALL_RIGHT=46, WALL_BOTTOM=22
// 内侧活动区：全角字符占2个宽度，x必须是偶数
const int INNER_MIN_X = 2;   // 左墙内侧（偶数起点）
const int INNER_MAX_X = 44;  // 右墙内侧（偶数终点）
const int INNER_MIN_Y = 2;   // 上墙内侧
const int INNER_MAX_Y = 21;  // 下墙内侧

Snake::Snake() {
    reset();
}

void Snake::reset() {
    body.clear();
    // ====================== 【变更2】初始位置也设为偶数x，和全角字符对齐 ======================
    body.push_back({ 10, 10 });
    body.push_back({ 8, 10 });  // x也是偶数
    body.push_back({ 6, 10 });  // x也是偶数
    dir = RIGHT;
    speed = 1;
    score = 0;
}

void Snake::move() {
    int x = body[0].first;
    int y = body[0].second;

    // 移动方向
    if (dir == UP) y--;
    if (dir == DOWN) y++;
    if (dir == LEFT) x -= 2;  // ====================== 【变更3】左右移动步长改为2，适配全角字符 ======================
    if (dir == RIGHT) x += 2; // ====================== 【变更3】左右移动步长改为2，适配全角字符 ======================

    // ====================== 【变更4】墙内循环穿墙逻辑（和新边界完美对齐）======================
    // 左边界穿出 → 右边界进入
    if (x < INNER_MIN_X) {
        x = INNER_MAX_X;
    }
    // 右边界穿出 → 左边界进入
    else if (x > INNER_MAX_X) {
        x = INNER_MIN_X;
    }
    // 上边界穿出 → 下边界进入
    if (y < INNER_MIN_Y) {
        y = INNER_MAX_Y;
    }
    // 下边界穿出 → 上边界进入
    else if (y > INNER_MAX_Y) {
        y = INNER_MIN_Y;
    }

    body.insert(body.begin(), { x, y });
    body.pop_back();
}

bool Snake::eatFood(Food& food) {
    if (body[0].first == food.getX() && body[0].second == food.getY()) {
        body.push_back(body.back());
        score += 10;
        return true;
    }
    return false;
}

bool Snake::checkCollision() {
    int x = body[0].first;
    int y = body[0].second;
    // 只撞自己死亡，绝不撞墙（和说明一致）
    for (int i = 1; i < body.size(); i++) {
        if (body[i].first == x && body[i].second == y) return true;
    }
    return false;
}

void Snake::setDirection(Direction d) { dir = d; }
Direction Snake::getDirection() { return dir; }
vector<pair<int, int>>& Snake::getBody() { return body; }
int Snake::getScore() { return score; }
int Snake::getSpeed() { return speed; }
void Snake::addSpeed() { if (speed < 5) speed++; }