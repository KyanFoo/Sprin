#include "PlayerMainBody.h"

Player::Player()
{
    position = CP_Vector_Set(0.0f, 0.0f);   // change to your spawn point later
    velocity = CP_Vector_Set(0.0f, 0.0f);   // standing still
    width = 00.0f;
    height = 00.0f;
    gravity = 1800.0f;
    bouncePower = 10.0f;
    //state = IDLE;
}