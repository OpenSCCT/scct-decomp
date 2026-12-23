// scalar.cpp -- small functions of one or more numbers

#include "../core/global_context.h"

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
