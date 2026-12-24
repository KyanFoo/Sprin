#include "PlayerMainBody.h"

Player::Player()
{
    position = CP_Vector_Set(0.0f, 0.0f);   // change to your spawn point later
    velocity = CP_Vector_Set(0.0f, 0.0f);   // standing still
    width = 00.0f;
    height = 00.0f;
    gravity = 1800.0f; //change to 3600.0f.
    bounceHeightPower = 5.0f;
    bounceWidthPower = 5.0f;
    bounceTimer = 0.0f;
    scrollValue = 0;
    //state = IDLE;
}