#include "MainEnvironment.h"
#include "PlayerMainBody.h"
#include "Platform.h"
#include "stdio.h"
#include "math.h"
#include <vector>

Player* Main_Player = nullptr;
std::vector<Platform> Platforms_List;
//Grid Layout
#define CELL_SIZE 60

CP_Color Background;
CP_Color PlayerCol;
float GameSpeed = 1;
float moveSpeed = 400;

bool RunOnce = false;   // outside the function, so it isn't reset every frame
const int MAX_PLATFORMS = 10;
const float MARGIN_CORNER = 50.0f;

void DrawPlatforms()
{
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    // your drawing loop
    for (size_t i = 0; i < Platforms_List.size(); ++i)
    {
        CP_Graphics_DrawRect(
            Platforms_List[i].plat_x,
            Platforms_List[i].plat_y,
            Platforms_List[i].plat_width,
            Platforms_List[i].plat_height
        );
    }
}

void CreatePlatform()
{
    float winW = (float)CP_System_GetWindowWidth();
    float winH = (float)CP_System_GetWindowHeight();
    float p_h = CELL_SIZE / 2.0f;

    // runs only once
    if (!RunOnce)
    {
        Platforms_List.clear();  // so restarting doesn't add extra

        // starting platform
        Platforms_List.push_back({ winW / 2, winH - 150, CELL_SIZE * 3.0f, p_h });
        RunOnce = true;
    }

    // fill up to 10
    while (Platforms_List.size() < MAX_PLATFORMS)   // .size(), not platforms
    {
        float p_w = CP_Random_RangeFloat(40.0f, CELL_SIZE * 3.0f);
        float p_x = CP_Random_RangeFloat(MARGIN_CORNER, winW - MARGIN_CORNER);    // away from corners
        float p_y = Platforms_List.back().plat_y - CP_Random_RangeFloat(80.0f, 150.0f);

        Platforms_List.push_back({ p_x, p_y, p_w, p_h });      // this stores it
    }

    DrawPlatforms();
}

void CollideWall(Player* p, float dt)
{
    p->position.x += p->velocity.x * dt;

    float winW = (float)CP_System_GetWindowWidth();

    if (p->position.x >= winW)
    {
        p->position.x = winW;
        p->bounceTimer = 0.15f;

        float bounceHeight = p->bounceWidthPower * CELL_SIZE;
        p->velocity.x = -sqrtf(1.0f * p->gravity * bounceHeight);
    }

    else if (p->position.x - p->width <= 0)
    {
        p->position.x = p->width;
        p->bounceTimer = 0.15f;

        float bounceHeight = p->bounceWidthPower * CELL_SIZE;
        p->velocity.x = sqrtf(1.0f * p->gravity * bounceHeight);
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

        float bounceHeight = p->bounceHeightPower * CELL_SIZE;            // cells -> pixels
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
    if (p->bounceTimer > 0.0f)
    {
        p->bounceTimer -= dt;  // still rebounding, ignore keys
    }
    else
    {
        if (CP_Input_KeyDown(KEY_A)) p->position.x -= moveSpeed * dt;
        if (CP_Input_KeyDown(KEY_D)) p->position.x += moveSpeed * dt;
    }

    p->velocity.x -= p->velocity.x * 5.0f * dt;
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

    CreatePlatform();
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