#include "InputSystem.h"
#include <conio.h>
#include <string.h>

InputSystem::InputSystem() {
    lastValidDir = RIGHT;
    memset(keyPressed, 0, sizeof(keyPressed));
}

bool InputSystem::isOpposite(Direction a, Direction b) {
    if (a == UP && b == DOWN) return true;
    if (a == DOWN && b == UP) return true;
    if (a == LEFT && b == RIGHT) return true;
    if (a == RIGHT && b == LEFT) return true;
    return false;
}

void InputSystem::update() {
    memset(keyPressed, 0, sizeof(keyPressed));

    while (_kbhit()) {
        int key = _getch();
        
        if (key == 0 || key == 224) {
            key = _getch();
            // 🔥 修复：方向键映射到 300+，远离普通键
            keyPressed[300 + key] = true;
        } else {
            keyPressed[key] = true;
        }
    }
}

bool InputSystem::isKeyPressed(int key) {
    return keyPressed[key];
}

Direction InputSystem::getValidDirection(Direction currentDir) {
    Direction nextDir = currentDir;

    // 🔥 修复：这里也改成 300+
    if (keyPressed[300 + 72]) { // UP
        if (!isOpposite(UP, currentDir)) nextDir = UP;
    }
    if (keyPressed[300 + 80]) { // DOWN
        if (!isOpposite(DOWN, currentDir)) nextDir = DOWN;
    }
    if (keyPressed[300 + 75]) { // LEFT
        if (!isOpposite(LEFT, currentDir)) nextDir = LEFT;
    }
    if (keyPressed[300 + 77]) { // RIGHT
        if (!isOpposite(RIGHT, currentDir)) nextDir = RIGHT;
    }

    return nextDir;
}