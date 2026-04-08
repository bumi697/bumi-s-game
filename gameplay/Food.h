#ifndef FOOD_H
#define FOOD_H

#include <vector>
using namespace std;

class Food {
private:
    int x, y;
public:
    void spawn(vector<pair<int, int>>& snakeBody);
    int getX();
    int getY();
};

#endif