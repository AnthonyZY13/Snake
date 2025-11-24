#include "snake.hpp"


std::vector<Vector2> Snake::getSnake()
{
    return snake;
}

enum LookDirection Snake::getLookDirection()
{
    return lD;
}

void Snake::autoMoveSnake()
{
    for(int i = 0 ; i < snake.size()-1; i++)
    {
        snake[i].x = snake[i+1].x;
        snake[i].y = snake[i+1].y;
    }
    Vector2* head = &snake[snake.size()-1];
    switch (lD)
    {
    case UP:
        head->y--;
        break;
    case DOWN:
        head->y++;
        break;
    case BACK:
        head->x--;
        break;
    case FRONT:
        head->x++;
        break;
    }

}

void Snake::playerMoveSnake()
{
    if(IsKeyDown(KEY_UP))
    {
        if(lD!=DOWN) lD = UP;
    }
    else if(IsKeyDown(KEY_DOWN))
    {
        if(lD!=UP) lD = DOWN;     
    }
    else if(IsKeyDown(KEY_LEFT))
    {
        if(lD!=FRONT) lD = BACK;
    }
    else if(IsKeyDown(KEY_RIGHT))
    {
        if(lD!=BACK) lD = FRONT;
    }
    autoMoveSnake();
}

void Snake::addSizeSnake()
{
    std::vector<Vector2> aux;
    Vector2 tail = snake[0];
    Vector2 v;
    switch (lD)
    {
    case UP:
        v.x = tail.x;
        v.y = tail.y++;
        break;
    case DOWN:
        v.x = tail.x;
        v.y = tail.y--;
        break;
    case BACK:
        v.x = tail.x++;
        v.y = tail.y;
        break;
    case FRONT:
        v.x = tail.x--;
        v.y = tail.y;
        break;
    }
    aux.push_back(v);
    for(auto& s : snake)
    {
        aux.push_back(s);
    }
    snake = aux;
}

void Snake::restartSnake()
{
    for(auto& s : snake)
    {
        snake.pop_back();
    }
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
    lD = FRONT;
}