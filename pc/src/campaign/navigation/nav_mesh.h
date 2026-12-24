// nav_mesh.h -- UENavMesh, the triangle mesh on which characters find their way
// The class name and its size come from the class registration. The names of the members and methods are
// invented: the scripts declare none.
#ifndef CAMPAIGN_NAVIGATION_NAV_MESH_H
#define CAMPAIGN_NAVIGATION_NAV_MESH_H

#include "../object/object.h"
#include "../math/core_math.h"

// One triangle: 0x3c bytes.
struct FNavTriangle {
    BYTE unk_0[0x3c];
};

// A named part of a mesh that can be switched: 0x14 bytes.
struct FSubNavMesh {
    FName Name;
    BYTE unk_4[0x10];
};

// Engine.ENavMesh: 0x29c bytes, 24 virtual functions (table at 0x110d7838)
class UENavMesh : public UObject {
public:
    BYTE unk_28[0x40];
    TArrayNoInit<FNavTriangle> Triangles;    // 0x68
    TArrayNoInit<FNavTriangle> Triangles74;  // 0x74
    BYTE unk_80[0xa0];
    TArrayNoInit<FSubNavMesh> SubNavMeshes;  // 0x120
    BYTE unk_12c[0x170];

    // Finds the triangle at a location, or -1, and the point on it.  0x158010
    void FindTriangle(FName SubNavMesh, const FVector &Location, INT &Triangle, FVector &Point, INT Guess,
        UBOOL bUnknown6, UBOOL bUnknown7, UBOOL bUnknown8, DWORD Flags);
    // Finds the triangle nearest to a location and the point on it.  0x15c380
    void FindNearestTriangle(FName SubNavMesh, const FVector &Location, INT &Triangle, FVector &Point, DWORD Flags, INT Guess,
        UBOOL bUnknown6, UBOOL bUnknown7);
};

#endif // CAMPAIGN_NAVIGATION_NAV_MESH_H
