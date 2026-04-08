#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

enum Direction { UP, DOWN, LEFT, RIGHT };

class InputSystem {
private:
    Direction lastValidDir;
    bool isOpposite(Direction a, Direction b);
    
    // 🔥 修复：数组改大到 512，绝对不会越界
    bool keyPressed[512]; 
    
public:
    InputSystem();
    void update();
    bool isKeyPressed(int key);
    Direction getValidDirection(Direction currentDir);
};

#endif