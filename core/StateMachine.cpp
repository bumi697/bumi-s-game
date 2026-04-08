#include "StateMachine.h"

StateMachine::StateMachine() {
    currentState = MENU;
}

void StateMachine::setState(GameState state) {
    currentState = state;
}

GameState StateMachine::getState() {
    return currentState;
}