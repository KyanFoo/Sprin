#include "Platform.h"
#include "MainEnvironment.h"
#include "cprocessing.h"

std::vector<Platform> Platforms_List;
bool hasRun = false;   // outside the function, so it isn't reset every frame

//Grid Layout
#define CELL_SIZE 60
const int MAX_PLATFORMS = 10;
const float MARGIN_CORNER = 50.0f;

void CreatePlatform()
{
    float winW = (float)CP_System_GetWindowWidth();
    float winH = (float)CP_System_GetWindowHeight();
    float p_h = CELL_SIZE / 2.0f;

    // runs only once
    if (!hasRun)
    {
        Platforms_List.clear();  // so restarting doesn't add extra

        // starting platform
        Platforms_List.push_back({ winW / 2, winH - 150, CELL_SIZE * 3.0f, p_h });
        hasRun = true;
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