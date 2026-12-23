// versus_sticky_cam_launch_users.cpp -- ordinary callers of what the sticky camera launcher calls
//
// Never a unit of its own. Built without /GL, so these functions keep the calling conventions
// their classes declare, as in retail.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_sticky_cam_launch.h"

UBOOL Users_StickyCamLaunch(FVector *V, FRotator *R, FCoords *C, AActor *Actor,
                            USPersistentData *Data, INT *Numbers)
{
    V[0] = R[0].Vector();
    C[0] = C[1] / R[1];
    return Actor->IsA(Actor->Class) + Data->eventCurLevelIsTutorial(Numbers[0], Numbers[1]);
}
