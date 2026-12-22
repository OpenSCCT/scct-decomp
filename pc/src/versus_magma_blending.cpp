// versus_magma_blending.cpp -- how the menu images choose their blending
#include "versus_build.h"
#include "versus_magma_blending.h"

// GetMagmaBlending (invented name)
// Turns the blend mode of a menu image into the blending of the canvas and the scale of its colors.
void GetMagmaBlending(INT BlendMode, INT &Blending, FLOAT &ColorScale)
{
    switch (BlendMode) {
    case 0:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 1:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 2:
        Blending = 0;
        ColorScale = 0.5f;
        break;
    case 3:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 4:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 5:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 6:
        Blending = 2;
        ColorScale = 1.0f;
        break;
    case 7:
        Blending = 2;
        ColorScale = 2.0f;
        break;
    case 8:
        Blending = 8;
        ColorScale = 0.5f;
        break;
    case 9:
        Blending = 8;
        ColorScale = 1.0f;
        break;
    case 10:
        Blending = 8;
        ColorScale = 2.0f;
        break;
    case 11:
        Blending = 5;
        ColorScale = 0.5f;
        break;
    case 12:
        Blending = 5;
        ColorScale = 1.0f;
        break;
    case 13:
        Blending = 5;
        ColorScale = 2.0f;
        break;
    case 14:
        Blending = 4;
        ColorScale = 0.5f;
        break;
    case 15:
        Blending = 4;
        ColorScale = 1.0f;
        break;
    case 16:
        Blending = 4;
        ColorScale = 2.0f;
        break;
    case 17:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 18:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 19:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 20:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 21:
        Blending = 1;
        ColorScale = 0.5f;
        break;
    case 22:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 23:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 24:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 25:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    default:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    }
}

// Takes the blending as the image drawing at 0x154600 does.
FLOAT Driver_GetImageColorScale(INT BlendMode, INT *Result)
{
    INT Blending;
    FLOAT ColorScale;
    GetMagmaBlending(BlendMode, Blending, ColorScale);
    *Result = Blending;
    return ColorScale;
}
