// motion_rectangle.h -- the rectangle on the screen that the motion tracking draws
#ifndef VERSUS_GAME_HUD_MOTION_RECTANGLE_H
#define VERSUS_GAME_HUD_MOTION_RECTANGLE_H

#include "../../../unreal_types.h"

// 0x10 bytes. The name is invented.
struct FMotionRectangle {
    FLOAT MinX, MaxX;
    FLOAT MinY, MaxY;

    FMotionRectangle(FLOAT X1, FLOAT X2, FLOAT Y1, FLOAT Y2)
    {
        if (X1 > X2) {
            MinX = X2;
            MaxX = X1;
        } else {
            MinX = X1;
            MaxX = X2;
        }
        if (Y1 > Y2) {
            MinY = Y2;
            MaxY = Y1;
        } else {
            MinY = Y1;
            MaxY = Y2;
        }
    }
};

#endif // VERSUS_GAME_HUD_MOTION_RECTANGLE_H
