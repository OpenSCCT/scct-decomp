// versus_splayercontroller_transform_users.cpp -- ordinary callers of the coordinate transforms
//
// Never a unit of its own. Built without /GL, so these functions keep the calling conventions
// their classes declare, as in retail.
#include "versus_sbase_launchers_layout.h"

#pragma inline_depth(0)

void Users_Transforms(FVector *V, FCoords *C)
{
    V[0] = V[1].TransformPointBy(*C);
    V[2] = V[3].TransformVectorBy(*C);
}
