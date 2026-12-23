// d3d/screen_rect.h -- a rectangle in pixels
#ifndef VERSUS_D3D_SCREEN_RECT_H
#define VERSUS_D3D_SCREEN_RECT_H

#include "../../unreal_types.h"

// The name is invented.
struct FScreenRect {
    INT X1, Y1, X2, Y2;

    FScreenRect() {}
    FScreenRect(INT InX1, INT InY1, INT InX2, INT InY2) : X1(InX1), Y1(InY1), X2(InX2), Y2(InY2) {}
};

#endif // VERSUS_D3D_SCREEN_RECT_H
