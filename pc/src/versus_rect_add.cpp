// versus_rect_add.cpp -- the sum of two rectangles
#include "versus_property_items.h"

// FRect::operator+. noinline stands for the callers this link does not have.
__declspec(noinline) FRect FRect::operator+(const FRect &R) const
{
    return FRect(Min + R.Min, Max + R.Max);
}

// Scaffolding for the link, not part of the unit.
void Driver_1f3e0(FRect *Rects)
{
    Rects[0] = Rects[1] + Rects[2];
    Rects[3] = Rects[4] + Rects[5];
}
