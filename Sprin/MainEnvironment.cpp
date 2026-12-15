#include "MainEnvironment.h"

CP_Color Background;
CP_Vector Playerpos;
CP_Color PlayerCol;
float diameter = 60;
float GameSpeed = 1;
float moveSpeed = 400;

//Gravity Force
CP_Vector Velocity;
float Gravity = 1800.0f;
float BounceSpeed = 900.0f;

void Bounce(CP_Vector* Playerpos, CP_Vector* Velocity, float dt)
{
    Velocity->y += Gravity * dt;
    Playerpos->y += Velocity->y * dt;

    float floorY = CP_System_GetWindowHeight() - diameter / 2.0f;
    if (Playerpos->y >= floorY)
    {
        Playerpos->y = floorY;
        Velocity->y = -BounceSpeed;   // same launch speed every time
    }
}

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

    CP_Settings_Fill(PlayerCol);
    CP_Graphics_DrawCircle(Playerpos.x, Playerpos.y, diameter);

    PlayerMovement(&Playerpos, dt);
    Bounce(&Playerpos, &Velocity, dt);
}

void Main_Exit(void)
{
}