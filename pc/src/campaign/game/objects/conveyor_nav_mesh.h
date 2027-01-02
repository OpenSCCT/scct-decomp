// conveyor_nav_mesh.h -- the triangle mesh that tells a conveyor which way its belt runs
#ifndef CAMPAIGN_GAME_OBJECTS_CONVEYOR_NAV_MESH_H
#define CAMPAIGN_GAME_OBJECTS_CONVEYOR_NAV_MESH_H

#include "../../actor/static_mesh_actor.h"
#include "../../navigation/nav_mesh.h"

// VIEW: part of UENavMesh, to be joined with navigation/nav_mesh.h. Here the search for a triangle tells whether it
// found one. The names of the two other methods are invented.
class UENavMeshOfConveyor : public UENavMesh {
public:
    UBOOL FindTriangle(FName SubNavMesh, const FVector &Location, INT &Triangle, FVector &Point, INT Guess,
        UBOOL bUnknown6, UBOOL bUnknown7, UBOOL bUnknown8, DWORD Flags);        // 0x158010
    void GetCommonEdge(INT TriangleA, INT TriangleB, INT *Edge);                // 0x158900
    void GetTriangleNormal(INT Triangle, FVector *Normal);                      // 0x15a010
    const FVector &GetCorner(INT Triangle, INT Corner) const;
};

// VIEW: ANavMeshActor, to be joined with its class. The members are those of the script class.
class ANavMeshActor : public AStaticMeshActor {
public:
    TArrayNoInit<AActor *> IgnoredBlockingActor;    // 0x340
    UENavMeshOfConveyor *NavMesh;                   // 0x34c
    DWORD bIntenseVerification : 1;                 // 0x350
};

#endif // CAMPAIGN_GAME_OBJECTS_CONVEYOR_NAV_MESH_H
