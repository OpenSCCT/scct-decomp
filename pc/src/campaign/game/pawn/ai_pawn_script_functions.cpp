// ai_pawn_script_functions.cpp -- the functions of AEAIPawn that scripts call
// Their names, numbers and parameters come from the retail script packages.

#include "../../mesh/skeletal_mesh.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../ai/ai_controller.h"
#include "../ai/ai_manager.h"
#include "ai_pawn.h"


// AEAIPawn::execCheckForBreathing (0x31bc70) -- script native 1901.
void AEAIPawn::execCheckForBreathing(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (MeshInstance) {
        DWORD Flags = ((USkeletalMeshInstance *)MeshInstance)->GetBreathingFlags();
        if (Flags & 0x200) {
            iNoiseMotion |= 1;
            return;
        }
        if (Flags & 0x400) {
            iNoiseMotion |= 0x40;
            return;
        }
        if (iNoiseMotion & 1)
            iNoiseMotion -= 1;
        if (iNoiseMotion & 0x40)
            iNoiseMotion -= 0x40;
    }
}

// AEAIPawn::execFindDistanceToFirstDoorOnPath (0x31bd00) -- script native 3056.
void AEAIPawn::execFindDistanceToFirstDoorOnPath(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FLOAT Distance = 0;
    for (INT i = 0; i < AI->ForcedPath.Num(); i++) {
        if (AI->CurrentNavMesh->Triangles(AI->ForcedPath(i)).Flags & 4) {
            if (i + 1 < AI->ForcedPath.Num()) {
                INT Next = AI->ForcedPath(i + 1);
                AActor *Door = AI->CurrentNavMesh->FindSpecialEdge(AI->ForcedPath(i), Next);
                if (Door)
                    Distance = (Location - Door->Location).Size2D();
            }
            break;
        }
    }
    *(FLOAT *)Result = Distance;
}

// AEAIPawn::execBumpedByDoor (0x31be00) -- script native 3057.
void AEAIPawn::execBumpedByDoor(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Door);
    P_FINISH;

    if (Door->bIsDoor) {
        AI->AIEvent.EventType = AI_HIT_BY_OBJECT;
        AI->AIEvent.EventTarget = Door;
        AI->AIEvent.EventLocation = Door->Location;
        AI->AIManager->AIEventCallBack(AI, AI->AIEvent);
    }
}
