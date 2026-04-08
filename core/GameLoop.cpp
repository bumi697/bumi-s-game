#include "GameLoop.h"

GameLoop::GameLoop() : running(true) {
    food.spawn(snake.getBody());
}

void GameLoop::update() {
    GameState state = stateMachine.getState();

    // ====================== 状态机逻辑 ======================
    if (state == MENU) {
        // Enter 开始游戏
        if (inputSystem.isKeyPressed(13)) {
            stateMachine.setState(RUNNING);
        }
        // 任意方向键也可以开始游戏（和说明一致）
        if (inputSystem.isKeyPressed(300 + 72) || inputSystem.isKeyPressed(300 + 80) ||
            inputSystem.isKeyPressed(300 + 75) || inputSystem.isKeyPressed(300 + 77) ||
            inputSystem.isKeyPressed('w') || inputSystem.isKeyPressed('W') ||
            inputSystem.isKeyPressed('s') || inputSystem.isKeyPressed('S') ||
            inputSystem.isKeyPressed('a') || inputSystem.isKeyPressed('A') ||
            inputSystem.isKeyPressed('d') || inputSystem.isKeyPressed('D')) {
            stateMachine.setState(RUNNING);
        }
    }
    else if (state == PAUSED) {
        // ESC 继续
        if (inputSystem.isKeyPressed(27)) {
            stateMachine.setState(RUNNING);
        }
        // 空格也可以继续（和说明一致）
        if (inputSystem.isKeyPressed(' ')) {
            stateMachine.setState(RUNNING);
        }
    }
    else if (state == GAME_OVER) {
        if (inputSystem.isKeyPressed('r') || inputSystem.isKeyPressed('R')) {
            snake.reset();
            food.spawn(snake.getBody());
            stateMachine.setState(MENU);
        }
        if (inputSystem.isKeyPressed('q') || inputSystem.isKeyPressed('Q') ||
            inputSystem.isKeyPressed('x') || inputSystem.isKeyPressed('X')) { // 支持X退出
            running = false;
        }
    }
    else if (state == RUNNING) {
        // 方向键 + WASD 双支持（和说明一致）
        Direction dir = inputSystem.getValidDirection(snake.getDirection());
        
        // 补充 WASD 支持
        if (inputSystem.isKeyPressed('w') || inputSystem.isKeyPressed('W')) {
            if (dir != DOWN) dir = UP;
        }
        if (inputSystem.isKeyPressed('s') || inputSystem.isKeyPressed('S')) {
            if (dir != UP) dir = DOWN;
        }
        if (inputSystem.isKeyPressed('a') || inputSystem.isKeyPressed('A')) {
            if (dir != RIGHT) dir = LEFT;
        }
        if (inputSystem.isKeyPressed('d') || inputSystem.isKeyPressed('D')) {
            if (dir != LEFT) dir = RIGHT;
        }

        snake.setDirection(dir);

        // ESC 或 空格 暂停
        if (inputSystem.isKeyPressed(27) || inputSystem.isKeyPressed(' ')) {
            stateMachine.setState(PAUSED);
        }

        // X 退出
        if (inputSystem.isKeyPressed('x') || inputSystem.isKeyPressed('X')) {
            running = false;
        }

        // 游戏逻辑
        if (timeSystem.isTimeToUpdate(120)) {
            snake.move();

            if (snake.eatFood(food)) {
                food.spawn(snake.getBody());
                snake.addSpeed();
            }

            if (snake.checkCollision()) {
                stateMachine.setState(GAME_OVER);
            }

            timeSystem.resetTimer();
        }
    }
}

void GameLoop::render() {
    renderSystem.clear();
    GameState state = stateMachine.getState();

    // 🔥 无论什么状态，都先画右侧固定面板
    renderSystem.drawRightPanel(snake.getScore(), 1);

    if (state == MENU) {
        renderSystem.drawMenu();
    }
    else if (state == PAUSED) {
        renderSystem.drawPause();
    }
    else if (state == GAME_OVER) {
        renderSystem.drawGameOver(snake.getScore());
    }
    else { 
        renderSystem.drawWall();
        renderSystem.drawSnake(snake);
        renderSystem.drawFood(food);
    }

    renderSystem.show();
}

void GameLoop::run() {
    while (running) {
        inputSystem.update(); 
        update();
        render();
        Sleep(1);
    }
}