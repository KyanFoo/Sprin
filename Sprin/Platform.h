#pragma once
#include "cprocessing.h"
#include <vector>

struct Platform
{
    float plat_x = 0.0f;
    float plat_y = 0.0f;
    float plat_width = 0.0f;
    float plat_height = 0.0f;
};

void CreatePlatform();
void DrawPlatforms();