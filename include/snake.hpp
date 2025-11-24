#pragma once
#include <vector>
#include "raylib.h"
#include <string>
#include "apple.hpp"


enum LookDirection {UP,DOWN,FRONT,BACK};

class Snake
{
    public:
        Snake()
        {
            int pos = 0;
            Vector2 v;
            v.x = pos;
            v.y = pos;
            for(int i = 0; i < 5; i++)
            {
                snake.push_back(v);
                v.x = ++pos;
                v.y = 0;
            }
        };
        
        
        void playerMoveSnake();
        std::vector<Vector2> getSnake();
        enum LookDirection getLookDirection();
        void addSizeSnake();
        void restartSnake();
    private:
        void autoMoveSnake();
        std::vector<Vector2> snake;
        enum LookDirection lD = FRONT;
};