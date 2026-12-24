#pragma once
#include "cprocessing.h"

struct Player
{
    //enum PLAYER_STATE
    //{
    //    IDLE = 0,     // value = row on the spritesheet
    //    JUMPING = 1,
    //    FALLING = 2,
    //    DEAD = 3
    //};

    CP_Vector position;   // CENTRE of the player
    CP_Vector velocity;
    float width;
    float height;
    float gravity;
    float bounceHeightPower;
    float bounceWidthPower;
    float bounceTimer;
    int scrollValue;
    //PLAYER_STATE state;

    Player();   // constructor: sets the default values
};