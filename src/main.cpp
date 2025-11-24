#include <raylib.h>
#include <iostream>
#include <GLFW/glfw3.h>
#include "snake.hpp"
#include "apple.hpp"


const int xLayout = 15;
const int yLayout = 15;
const int sizeLayout = 20;
const int windowWidth = xLayout * sizeLayout;    
const int windowHeight = yLayout * sizeLayout; 

double speed = 0.12;
bool appleAlreadyCreated = false;
bool lostGame = false;
int points = 0;
double lastTime;
int fontSize = 16;

Texture2D snakeTexture;
Texture2D appleTexture;
Texture2D snakeHeadTexture;
Rectangle rect;

void generateApple(Apple &apple);
void checkCollitions(Snake &snake,Apple &apple);
void loseGame();
void restartGame(Snake &snake,Apple *&apple);

void drawLayout();
void drawSnake(Snake &snake);
void drawApple(Apple &apple);
void drawGame(Snake &snake, Apple &apple);

void drawLostGame();


int main() {

    Snake* snake = new Snake();
    Apple* apple = nullptr;

    InitWindow(windowWidth, windowHeight, "Snake");

    Image image = LoadImage("../res/snakeTexture.png");
    snakeTexture = LoadTextureFromImage(image);
    UnloadImage(image);

    image = LoadImage("../res/apple.png");
    appleTexture = LoadTextureFromImage(image);
    UnloadImage(image);

    image = LoadImage("../res/snakeHeadTexture.png");
    snakeHeadTexture = LoadTextureFromImage(image);
    UnloadImage(image);

    rect.x = 0;
    rect.y = 0;
    rect.height = sizeLayout;
    rect.width = sizeLayout;

    if(!glfwInit()) return -1;
    lastTime = glfwGetTime();


    while (!WindowShouldClose())
    {
        BeginDrawing();
        if(lostGame && IsKeyPressed(KEY_X))
        {
            restartGame(*snake,apple);
        }

        if(!lostGame) {
            ClearBackground(RAYWHITE);
            if(!appleAlreadyCreated)
            {
                delete apple;
                apple = new Apple(xLayout,yLayout,*snake);
                appleAlreadyCreated = true;
            }
            checkCollitions(*snake,*apple);
            if(!lostGame)
            {
                drawGame(*snake,*apple);
                double currentTime = glfwGetTime();
                double elapsed = currentTime - lastTime;
                if(elapsed >= speed)
                {
                    snake->playerMoveSnake();
                    lastTime = glfwGetTime();
                }
            }
        }
        if(lostGame)
        {
            drawLostGame();
        }
        EndDrawing();
    } 

    UnloadTexture(snakeTexture);
    CloseWindow();
    return 0;
}


void drawLayout()
{
    for(int i = 0; i < windowWidth ; i+=sizeLayout)
    {
        for (int j = 0; j < windowHeight; j+=sizeLayout)
        {
            DrawRectangleLines(i,j,sizeLayout,sizeLayout,BLACK);
        }
    }
}

void drawSnake(Snake &snake)
{
    int displacementX = 0 ; int displacementY = 0;
    for(auto& s : snake.getSnake())
    {
        displacementX = sizeLayout * s.x;
        displacementY = sizeLayout * s.y;

        Vector2 pos; pos.x = displacementX; pos.y = displacementY;
        if(s.x == snake.getSnake().back().x && s.y == snake.getSnake().back().y)
        {
            float rotation;
            switch (snake.getLookDirection())
            {
            case UP:
                rotation = 270.0;
                break;
            case DOWN:
                rotation = 90.0;
                break;
            case FRONT:
                rotation = 0;
                break;
            case BACK:
                rotation = 180.0;
                break;
            }
            DrawTexturePro(
                snakeHeadTexture,
                Rectangle{0, 0, (float) snakeHeadTexture.width, (float) snakeHeadTexture.height},  
                Rectangle{(float)displacementX + sizeLayout/2, (float)displacementY + sizeLayout/2, sizeLayout, sizeLayout},        
                Vector2{sizeLayout/2, sizeLayout/2},             
                rotation,                               
                RAYWHITE
            );
        }else
        {
            DrawTextureV(snakeTexture,pos,RAYWHITE);
        }


    }
}

void drawApple(Apple &apple)
{
    int displacementX = sizeLayout * apple.getPosition().x;
    int displacementY = sizeLayout * apple.getPosition().y;
    DrawTexture(appleTexture,displacementX,displacementY,RAYWHITE);
}

void drawGame(Snake &snake, Apple &apple)
{
    drawLayout();
    drawApple(apple);
    drawSnake(snake);
}

void checkCollitions(Snake &snake,Apple &apple)
{
    Vector2 head = snake.getSnake()[snake.getSnake().size()-1];
    if(head.x == apple.getPosition().x && head.y == apple.getPosition().y)
    {
        points++;
        appleAlreadyCreated = false;
        snake.addSizeSnake();
    }
    if(head.x == -1 || head.x == xLayout || head.y == -1 || head.y == yLayout)
    {
        loseGame();
    }
    for(int i = 0; i < snake.getSnake().size()-1; i++)
    {
        if(head.x == snake.getSnake()[i].x && head.y == snake.getSnake()[i].y)
        {
            loseGame();
        }
    }
}

void loseGame()
{
    lostGame = true;
}

void drawLostGame()
{
    ClearBackground(RAYWHITE);

    std::string text = "¡Has perdido! Tu puntuación es: " + std::to_string(points);
    DrawText(text.c_str(), windowWidth/2-125, windowHeight/2-50, fontSize, RED);

    text = "Pulsa x para volver a empezar";
    DrawText(text.c_str(), windowWidth/2-125, windowHeight/2-25, fontSize, RED);
}

void restartGame(Snake &snake,Apple *&apple)
{
    points = 0;
    lostGame = false;
    appleAlreadyCreated = false;
    snake.restartSnake();
    apple = new Apple(xLayout,yLayout,snake);
    lastTime = glfwGetTime();
}