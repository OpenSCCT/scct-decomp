// scalar.cpp -- small functions of one or more numbers

#include "../core/global_context.h"
#include "../window/property_items.h"

// Two small float helpers.
// Earlier notes cite UE2.

// Abs_4f020: absolute value (appFabs-style), compared against a global zero.
float Abs_4f020(float A)
{
    return (A >= FloatZero_10c109f8) ? A : -A;
}

// Select3_4f040: three-way select.
float Select3_4f040(float A, float B, float C)
{
    if (A < B)
        return B;
    if (A < C)
        return A;
    return C;
}

// FRect::operator+. noinline stands for the callers this link does not have.
__declspec(noinline) FRect FRect::operator+(const FRect &R) const
{
    return FRect(Min + R.Min, Max + R.Max);
}

// Scaffolding for the link, not part of the units.
void Driver_1f3e0(FRect *Rects)
{
    Rects[0] = Rects[1] + Rects[2];
    Rects[3] = Rects[4] + Rects[5];
}
