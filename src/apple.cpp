#include "apple.hpp"

Apple::Apple(int maxX, int maxY,Snake &snake)
{
    bool validPosition = false;
    srand(time(0));
    while(!validPosition)
    {
        validPosition = true;
        position.x = rand() % maxX;
        position.y = rand() % maxY;
        for(auto& s : snake.getSnake())
        {
            if(position.x == s.x && position.y == s.y) validPosition = false;
        }
    }

}


Vector2 Apple::getPosition()
{
    return position;
}