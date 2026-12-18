#include "MainEnvironment.h"
#include "PlayerMainBody.h"
#include "stdio.h"
#include "math.h"

Player* Main_Player = nullptr;

//Grid Layout
#define CELL_SIZE 60

CP_Color Background;
CP_Color PlayerCol;
float GameSpeed = 1;
float moveSpeed = 400;

void CollideWall(Player* p, float dt)
{
    float winW = (float)CP_System_GetWindowWidth();

    if (p->position.x > winW)
    {
        p->position.x = winW;

        if (p->position.x == winW)
        {
            p->velocity.x += 1800.0f;
            p->position.x -= p->velocity.x * dt;

            printf("HitRight");
        }
    }
    else if (p->position.x - p->width < 0.0f)
    {
        printf("HitLeft");
        p->position.x = p->width;
    }
}

void Bounce(Player* p, float dt)
{
    p->velocity.y += p->gravity * dt;
    p->position.y += p->velocity.y * dt;

    float floorY = CP_System_GetWindowHeight();
    if (p->position.y >= floorY)
    {
        p->position.y = floorY;

        float bounceHeight = p->bouncePower * CELL_SIZE;            // cells -> pixels
        p->velocity.y = -sqrtf(2.0f * p->gravity * bounceHeight);   // same launch speed every time
    }
}

void DrawPlayer(Player* p)
{
    CP_Settings_Fill(PlayerCol);
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Graphics_DrawRect(p->position.x - p->width / 2.0f, p->position.y - p->height / 2.0f, p->width, p->height);
}

void PlayerMovement(Player* p, float dt)
{
    if (CP_Input_KeyDown(KEY_A))
    {
        p->position.x -= moveSpeed * dt;
    }
    if (CP_Input_KeyDown(KEY_D))
    {
        p->position.x += moveSpeed * dt;
    }
}

void PrintGridLayout()
{
    float winW = (float)CP_System_GetWindowWidth();
    float winH = (float)CP_System_GetWindowHeight();
    int cols = (int)(winW / CELL_SIZE);   // 900 / 60 = 15
    int rows = (int)(winH / CELL_SIZE);   // 1380 / 60 = 23

    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 60));  // faint lines

    // vertical lines
    for (int i = 1; i <= cols; i++)
    {
        CP_Graphics_DrawLine(CELL_SIZE * i, 0, CELL_SIZE * i, winH);
    }

    // horizontal lines
    for (int j = 1; j < rows; j++)
    {
        CP_Graphics_DrawLine(0.0f, CELL_SIZE * j, winW, CELL_SIZE * j);
    }
}

void Main_Init(void)
{
    Background = CP_Color_Create(174.0f, 174.0f, 179.0f, 255.0f);
    CP_Graphics_ClearBackground(Background);

    if (Main_Player == nullptr)
    {
        Main_Player = new Player();     // avoid leaking if Init runs twice
    }

    PlayerCol = CP_Color_Create(225.0f, 0.0f, 0.0f, 255.0f);
    Main_Player->position = CP_Vector_Set(450.0f, 750.0f);
    Main_Player->velocity = CP_Vector_Set(0.0f, 0.0f);
    Main_Player->width = 1.5f * CELL_SIZE;      // 120 px
    Main_Player->height = 2.0f * CELL_SIZE;     // 90 px
}

void Main_Update(void)
{
    float dt = CP_System_GetDt() * GameSpeed;

    CP_Graphics_ClearBackground(Background);
    PrintGridLayout();

    PlayerMovement(Main_Player, dt);
    CollideWall(Main_Player, dt);
    Bounce(Main_Player, dt);

    DrawPlayer(Main_Player);
}

void Main_Exit(void)
{
    delete Main_Player;
    Main_Player = nullptr;   // so a later Init can safely create a new one
}