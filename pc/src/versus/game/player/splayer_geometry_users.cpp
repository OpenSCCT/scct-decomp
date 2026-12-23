// splayer_geometry_users.cpp -- ordinary callers of the inline vector math
//
// Never a unit of its own. Built without /GL, so these functions keep the calling conventions
// their classes declare, as in retail.
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

#pragma inline_depth(0)

void Users_geometry(FVector *V, FCoords *C, FRotator *R, FCheckResult *Hit)
{
    V[0] = V[1] - V[2];
    V[3] = 2.0f * V[4];
    V[5] = R->Vector();
    V[0].X = V[1].Size();
    V[6] = V[7].TransformVectorBy(*C);
    C[0] = C[1] / *R;
    C[2] *= C[3];
    V[8].Normalize();
    Hit[0] = FCheckResult(1.0f, Hit);
}
