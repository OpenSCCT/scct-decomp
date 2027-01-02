// ai_controller_door_wait.cpp -- how AEAIController locks the triangles of a door or waits for it
#include "ai_controller_action_views.h"
#include "nav_mesh_views.h"

// AEAIController::StartDoor (0x2b3300) -- takes the door between two triangles when it is near, or waits while another
// character has it. The name is invented.
UBOOL AEAIControllerView::StartDoor(INT TriangleA, INT TriangleB, FVector Place, UBOOL &bUsesDoor)
{
    if ((CurrentNavMesh->Triangles(TriangleA).Flags & 1) && (CurrentNavMesh->Triangles(TriangleB).Flags & 1)) {
        bUsesDoor = 1;
        if ((Place - EPawn->Location).Size2D() < EPawn->CollisionRadius * 6.0f) {
            if ((HasTriangleFlags(TriangleA, 2) || HasTriangleFlags(TriangleB, 2))
                && !(LockedTriangle[0] == TriangleA && LockedTriangle[1] == TriangleB)
                && !(LockedTriangle[0] == TriangleB && LockedTriangle[1] == TriangleA)) {
                Wait(GetDefaultFocus(0), 1, NAME_None, 1, GDefaultVector, 0, 0);
                return 1;
            }
            LockedTriangle[0] = TriangleA;
            LockedTriangle[1] = TriangleB;
            CurrentSpecialInfo = 2;
            LockTriangle(2);
            UBOOL bFound = 0;
            if (FindDoor(Place, bFound) || bFound)
                return 1;
        }
    } else {
        bUsesDoor = 0;
    }
    return 0;
}
