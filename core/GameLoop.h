#ifndef GAMELOOP_H
#define GAMELOOP_H

#include "StateMachine.h"
#include "systems/InputSystem.h"
#include "systems/RenderSystem.h"
#include "systems/TimeSystem.h"
#include "gameplay/Snake.h"
#include "gameplay/Food.h"

class GameLoop {
private:
    bool running;
    StateMachine stateMachine;
    InputSystem inputSystem;
    RenderSystem renderSystem;
    TimeSystem timeSystem;
    Snake snake;
    Food food;

    void processInput();
    void update();
    void render();
public:
    GameLoop();
    void run();
};

#endif