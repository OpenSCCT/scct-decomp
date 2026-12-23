// versus_d3d_projector_link.cpp -- the vector function that the projector setup calls, linked in
// as context
//
// Never a unit of its own. The body follows the recorded unit at 0x4f7a0 in
// versus_vd3_item_0201.cpp. With it the link knows that the call only writes the vector.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_types.h"

#define SMALL_NUMBER (1.e-8f)

extern "C" double __cdecl sqrt(double);

UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;

    if (SquareSum >= SMALL_NUMBER) {
        FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}
