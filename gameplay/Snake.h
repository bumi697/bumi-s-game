#ifndef SNAKE_H
#define SNAKE_H

#include <vector>
#include "systems/InputSystem.h"
#include "gameplay/Food.h"

using namespace std;

class Snake {
private:
    vector<pair<int, int>> body;
    Direction dir;
    int speed;
    int score;
public:
    Snake();
    void reset();
    void move();
    bool eatFood(Food& food);
    bool checkCollision();
    void setDirection(Direction d);
    Direction getDirection();
    vector<pair<int, int>>& getBody();
    int getScore();
    int getSpeed();
    void addSpeed();
};

#endif