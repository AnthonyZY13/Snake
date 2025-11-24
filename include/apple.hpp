#pragma once
#include "raylib.h"
#include "cstdlib"
#include "ctime"
#include "snake.hpp"

class Snake;

class Apple
{
    public:
        Apple(int maxX, int maxY,Snake &snake);
        Vector2 getPosition();
    private:
        Vector2 position;
};