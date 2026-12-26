#include "MainEnvironment.h"
#include "PlayerMainBody.h"
#include "Platform.h"
#include "stdio.h"
#include "math.h"
#include <vector>

Player* Main_Player = nullptr;
std::vector<Platform> Platforms_List;

CP_Image Forest_Background;

#define CELL_SIZE 60

CP_Color Background;
CP_Color PlayerCol;
float GameSpeed = 1.0f;
float moveSpeed = 400.0f;

const int MAX_PLATFORMS = 20;
const int SCORLL_THRESOLD = 460;
const int SCROLL_BOTTOM_THRESHOLD = 1200;
int scrollTotal = 0;
const int SCROLL_LEEWAY = CELL_SIZE * 5;

void ScrollUpdatePlatform(int scrollValue)
{
    for (size_t i = 0; i < Platforms_List.size(); ++i)
    {
        Platforms_List[i].plat_y += scrollValue;
    }
}

void DrawPlatforms()
{
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));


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

    // starting platform
    if (Platforms_List.empty())
    {
        Platforms_List.push_back({ winW / 2, winH - 150, CELL_SIZE * 3.0f, p_h });
    }

    // remove platforms that went below the screen (oldest = lowest)
    while (Platforms_List.size() > 1 && Platforms_List.front().plat_y > winH + p_h + SCROLL_LEEWAY)
    {
        Platforms_List.erase(Platforms_List.begin());
    }

    // fill up to the limit platforms, 10
    while (Platforms_List.size() < MAX_PLATFORMS)   // .size(), not platforms
    {
        float p_w = CP_Random_RangeFloat(CELL_SIZE, CELL_SIZE * 3.0f);
        float half_w = p_w / 2.0f;
        float p_x = CP_Random_RangeFloat(CELL_SIZE + half_w, winW - CELL_SIZE - half_w);    // away from corners
        float p_y = Platforms_List.back().plat_y - CP_Random_RangeFloat(CELL_SIZE*2, 150.0f);

        Platforms_List.push_back({ p_x, p_y, p_w, p_h });      // this stores it
    }

    DrawPlatforms();
    ScrollUpdatePlatform(Main_Player->scrollValue);
}

void CollideWall(Player* p, float dt)
{
    p->position.x += p->velocity.x * dt;

    float winW = (float)CP_System_GetWindowWidth();
    float halfW = p->width / 2.0f;
    float bounceHeight = p->bounceWidthPower * CELL_SIZE;
    float bounceLaunch = sqrtf(1.0f * p->gravity * bounceHeight);

    if (p->position.x + halfW >= winW)
    {
        p->position.x = winW - halfW;
        p->velocity.x = -bounceLaunch;

        p->bounceTimer = 0.15f;
    }

    else if (p->position.x - halfW <= 0.0f)
    {
        p->position.x = halfW;
        p->velocity.x = bounceLaunch;

        p->bounceTimer = 0.15f;
    }
}

void Bounce(Player* p, float dt)
{
    float halfW = p->width / 2.0f;
    float halfH = p->height / 2.0f;

    // feet position BEFORE moving
    float P_prevBottom = p->position.y + halfH;

    // apply gravity and move
    p->velocity.y += p->gravity * dt;
    p->position.y += p->velocity.y * dt;

    // feet position AFTER moving
    float P_bottom = p->position.y + halfH;

    // floor check
    float floorYaxis = CP_System_GetWindowHeight();
    bool  landed = P_bottom >= floorYaxis;

    // platform check, only while falling
    if (p->velocity.y > 0)
    {
        for (int i = 0; i < Platforms_List.size(); i++)
        {
            float plat_x = Platforms_List[i].plat_x;
            float plat_y = Platforms_List[i].plat_y;
            float platHalf_w = Platforms_List[i].plat_width / 2.0f;
            float platHalf_h = Platforms_List[i].plat_height / 2.0f;

            float plat_Top = plat_y - platHalf_h;
            float plat_Left = plat_x - platHalf_w;
            float plat_Right = plat_x + platHalf_w;

            // OverlapX = player right > plat_Left && player left < plat_Right
            // X axis: Is the player above it, not off to a side ?
            bool overlap_Xaxis = p->position.x + halfW > plat_Left && p->position.x - halfW < plat_Right;

            // crossedTop = P_prevBottom <= plat_Top && P_bottom >= plat_Top
            // Y axis : Did the feet pass the top this frame ?
            bool overlap_Yaxis = P_prevBottom <= plat_Top && P_bottom >= plat_Top;

            // if several were crossed, keep the highest one
            if (overlap_Xaxis && overlap_Yaxis && plat_Top <= floorYaxis)
            {
                floorYaxis = plat_Top;
                landed = true;
            }
        }
    }

    // snap and bounce (same for floor and platform)
    if (landed)
    {
        p->position.y = floorYaxis - halfH;

        float bounceHeight = p->bounceHeightPower * CELL_SIZE;      // cells -> pixels
        p->velocity.y = -sqrtf(2.0f * p->gravity * bounceHeight);   // same launch speed every time
    }
}

void DrawPlayer(Player* p)
{
    CP_Settings_Fill(PlayerCol);
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Graphics_DrawRect(p->position.x, p->position.y, p->width, p->height);
}

void PlayerMovement(Player* p, float dt)
{
    if (p->bounceTimer > 0.0f)
    {
        p->bounceTimer -= dt;  // still rebounding, ignore keys
    }
    else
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

    p->velocity.x -= p->velocity.x * 5.0f * dt;     // friction on the wall rebound
}

void PrintGridLayout()
{
    float winW = (float)CP_System_GetWindowWidth();
    float winH = (float)CP_System_GetWindowHeight();
    int cols = (int)(winW / CELL_SIZE);   // 900 / 60 = 15
    int rows = (int)(winH / CELL_SIZE);   // 1380 / 60 = 23

    CP_Settings_Stroke(CP_Color_Create(225, 225, 225, 225));
    CP_Graphics_DrawLine(0, SCORLL_THRESOLD, winH, SCORLL_THRESOLD);
    CP_Graphics_DrawLine(0, SCROLL_BOTTOM_THRESHOLD, winH, SCROLL_BOTTOM_THRESHOLD);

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

void DrawBackground(Player* p)
{
    float winW = (float)CP_System_GetWindowWidth();
    float winH = (float)CP_System_GetWindowHeight();

    float halfH = p->height / 2.0f;
    float p_Top = p->position.y - halfH;
    float p_Bottom = p->position.y + halfH;

    p->scrollValue = 0;
    if (p_Top < SCORLL_THRESOLD)
    {
        p->scrollValue = (int)(SCORLL_THRESOLD - p_Top);
    }
    else if (p_Bottom > SCROLL_BOTTOM_THRESHOLD)
    {
        p->scrollValue = (int)(SCROLL_BOTTOM_THRESHOLD - p_Bottom);
        // never scroll below the starting view
        if (p->scrollValue < -scrollTotal)
        {
            p->scrollValue = -scrollTotal;
        }
    }
    scrollTotal += p->scrollValue;      //Continuously add when jumping up
    p->position.y += p->scrollValue;

    // copy on screen
    CP_Image_Draw(Forest_Background, winW / 2, winH / 2, winW, winH, 255);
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
    Main_Player->width = 1.5f * CELL_SIZE;      // 90 px
    Main_Player->height = 2.0f * CELL_SIZE;     // 120 px
    Main_Player->bounceTimer = 0.0f;
    Main_Player->scrollValue = 0;

    Forest_Background = CP_Image_Load("./Assets/Forest_Spring_Background.png");

    if (!Platforms_List.empty())
    {
        Platforms_List.clear();     // start with no leftover platforms
    }
}

void Main_Update(void)
{
    float dt = CP_System_GetDt() * GameSpeed;

    PlayerMovement(Main_Player, dt);
    CollideWall(Main_Player, dt);
    Bounce(Main_Player, dt);

    CP_Graphics_ClearBackground(Background);
    DrawBackground(Main_Player);
    PrintGridLayout();
    CreatePlatform();
    DrawPlayer(Main_Player);
}

void Main_Exit(void)
{
    delete Main_Player;
    Main_Player = nullptr;   // so a later Init can safely create a new one

    CP_Image_Free(Forest_Background);
}