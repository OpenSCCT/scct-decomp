// versus_player_cam_trace.cpp -- ASPlayerCam::TraceFromTarget
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_level.h"

// ASPlayerCam::TraceFromTarget: how far a box of size Extent gets from Start on its way to End. The
// pawn that the camera follows does not stop it. Name invented.
__declspec(noinline) FVector ASPlayerCam::TraceFromTarget(const FVector &Start,
                                                          const FVector &End,
                                                          const FVector &Extent,
                                                          DWORD TraceFlags)
{
    FCheckResult Hit;
    if (!GetLevel()->SingleLineCheck(Hit, m_sam, End, Start, TraceFlags & ~TRACE_Pawns,
                                     Extent))
        return Hit.Location;
    return End;
}

// Scaffolding for the link, not part of the unit.
void Driver_TraceFromTarget(ASPlayerCam *Camera, FVector *Points, DWORD Flags)
{
    Points[0] = Camera->TraceFromTarget(Points[1], Points[2], Points[6], Flags);
    Points[3] = Camera->TraceFromTarget(Points[4], Points[5], Points[7], Flags + 2);
}
