#ifndef STATEMACHINE_H
#define STATEMACHINE_H

enum GameState { MENU, RUNNING, PAUSED, GAME_OVER };

class StateMachine {
private:
    GameState currentState;
public:
    StateMachine();
    void setState(GameState state);
    GameState getState();
};

#endif