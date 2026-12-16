#include "MainEnvironment.h"
#include "stdio.h"

//Grid Layout
#define CELL_SIZE 60

CP_Color Background;
CP_Vector Playerpos;
CP_Color PlayerCol;
float GameSpeed = 1;
float moveSpeed = 400;

//Player Size
float diameter = 100;
float PlayerW = 1.5f * CELL_SIZE;   // 90 px wide
float PlayerH = 2.0f * CELL_SIZE;   // 120 px tall

//Gravity Force
CP_Vector Velocity;
float Gravity = 1800.0f;
float BounceSpeed = 900.0f;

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

void DrawPlayer(CP_Vector* Playerpos)
{
    CP_Settings_Fill(PlayerCol);
    //CP_Graphics_DrawCircle(Playerpos->x, Playerpos->y, diameter);
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Graphics_DrawRect(Playerpos->x - PlayerW / 2.0f, Playerpos->y - PlayerH / 2.0f, PlayerW, PlayerH);
}

void Bounce(CP_Vector* Playerpos, CP_Vector* Velocity, float dt)
{
    Velocity->y += Gravity * dt;
    Playerpos->y += Velocity->y * dt;

    //float floorY = CP_System_GetWindowHeight() - diameter / 2.0f;
    float floorY = CP_System_GetWindowHeight();
    if (Playerpos->y >= floorY)
    {
        Playerpos->y = floorY;
        Velocity->y = -BounceSpeed;   // same launch speed every time
    }
}

void CollideWall(CP_Vector* Playerpos)
{
    float winW = (float)CP_System_GetWindowWidth();

    if (Playerpos->x > winW)
    {
        printf("HitRight");
        Playerpos->x = winW;
    }
    else if (Playerpos->x - PlayerW < 0.0f)
    {
        printf("HitLeft");
        Playerpos->x = PlayerW;
    }
}

//void WrapAroundScreen(CP_Vector* Playerpos)
//{
//    float winW = (float)CP_System_GetWindowWidth();
//    //float radius = diameter / 2.0f;
//    float halfW = PlayerW / 2.0f;
//
//    //if (Playerpos->x - radius > winW)       // fully off the right side
//    //{
//    //    Playerpos->x = -radius;             // appear just off the left side
//    //}
//    //else if (Playerpos->x + radius < 0.0f)  // fully off the left side
//    //{
//    //    Playerpos->x = winW + radius;       // appear just off the right side
//    //}
//
//    if (Playerpos->x - halfW > winW)         // fully off the right side
//    {
//        Playerpos->x = -halfW;               // appear just off the left side
//    }
//    else if (Playerpos->x + halfW < 0.0f)    // fully off the left side
//    {
//        Playerpos->x = winW + halfW;         // appear just off the right side
//    }
//}

void PlayerMovement(CP_Vector* position, float dt)
{
    if (CP_Input_KeyDown(KEY_A))
    {
        position->x -= moveSpeed * dt;
    }
    if (CP_Input_KeyDown(KEY_D))
    {
        position->x += moveSpeed * dt;
    }
}

void Main_Init(void)
{
    Background = CP_Color_Create(174.0f, 174.0f, 179.0f, 255.0f);
    CP_Graphics_ClearBackground(Background);

    PlayerCol = CP_Color_Create(225.0f, 0.0f, 0.0f, 255.0f);
    Playerpos = CP_Vector_Set(450.0f, 750.0f);

    Velocity = CP_Vector_Set(0.0f, 0.0f);
}

void Main_Update(void)
{
    float dt = CP_System_GetDt() * GameSpeed;

    CP_Graphics_ClearBackground(Background);

    PrintGridLayout();

    PlayerMovement(&Playerpos, dt);
    //WrapAroundScreen(&Playerpos);
    CollideWall(&Playerpos);
    Bounce(&Playerpos, &Velocity, dt);

    DrawPlayer(&Playerpos);
}

void Main_Exit(void)
{
}