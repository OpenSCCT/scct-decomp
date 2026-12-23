// versus_skeletal_frame_users.cpp -- ordinary callers, compiled without /GL as link context
//
// Never a unit of its own. Retail reaches these destructors from objects outside the link-time
// code generation, so they keep the ordinary convention there.
#include "versus_skeletal_frame_types.h"

void UseFrameArrays(INT Count)
{
    TArray<FVector> Positions;
    Positions.Add(Count);
    TArray<BYTE> States;
    States.Add(Count);
    TArray<INT> Links;
    Links.Add(Count);
}
