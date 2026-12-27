// nav_mesh.h -- UENavMesh, the triangle mesh on which characters find their way
// The class name and its size come from the class registration. The names of the members and methods are
// invented: the scripts declare none.
#ifndef CAMPAIGN_NAVIGATION_NAV_MESH_H
#define CAMPAIGN_NAVIGATION_NAV_MESH_H

#include "../object/object.h"
#include "../math/core_math.h"

// One triangle: 0x3c bytes.
struct FNavTriangle {
    BYTE unk_0[0xc];
    INT Neighbors[3];       // the triangles behind the three sides, or -1; the name is invented
    BYTE unk_18[0x10];
    INT bCrouchOnly;        // the name is invented
    DWORD Flags;            // 4: a door or the like stands on the way to the next triangle
    BYTE unk_30[4];
    DWORD SubNavMeshMask;   // one bit for each switched-off part; the name is invented
    BYTE unk_38[4];
};

// A named part of a mesh that can be switched: 0x14 bytes.
struct FSubNavMesh {
    FName Name;
    BYTE unk_4[0x10];
};

// Engine.ENavMesh: 0x29c bytes, 24 virtual functions (table at 0x110d7838)
class UENavMesh : public UObject {
public:
    BYTE unk_28[0x28];
    TArrayNoInit<FVector> Vertices;          // 0x50; the name is invented
    BYTE unk_5c[0xc];
    TArrayNoInit<FNavTriangle> Triangles;    // 0x68
    TArrayNoInit<FNavTriangle> Triangles74;  // 0x74
    BYTE unk_80[0x58];
    // The sides without a neighbour, three numbers for each: two vertices and flags. The names are invented.
    TArrayNoInit<INT> Borders;               // 0xd8
    BYTE unk_e4[0xc];
    TArrayNoInit<INT> SoldierBorders;        // 0xf0, for soldiers
    BYTE unk_fc[0x24];
    TArrayNoInit<FSubNavMesh> SubNavMeshes;  // 0x120
    BYTE unk_12c[0x170];

    // Finds the triangle at a location, or -1, and the point on it.  0x158010
    void FindTriangle(FName SubNavMesh, const FVector &Location, INT &Triangle, FVector &Point, INT Guess,
        UBOOL bUnknown6, UBOOL bUnknown7, UBOOL bUnknown8, DWORD Flags);
    // Finds the triangle nearest to a location and the point on it.  0x15c380
    void FindNearestTriangle(FName SubNavMesh, const FVector &Location, INT &Triangle, FVector *Point,
        DWORD Flags, INT Guess, UBOOL bUnknown6, UBOOL bUnknown7);
    // The index of a named part, or -1. The name is invented.  0x157fd0
    INT FindSubNavMesh(FName Name);
    // Whether a straight way leads from one location to another. The name is invented.  0x15e5d0
    UBOOL IsWayFree(FName SubNavMesh, const FVector &Start, const FVector &End, FVector vUnknown,
        UBOOL bUnknown5, INT iUnknown6, INT iUnknown7);
    // Whether two triangles lie in zones that touch. The name is invented.  0x15b510
    UBOOL AreNeighbors(const INT &TriangleA, const INT &TriangleB);
    // The way from one triangle to a neighbour; Type receives its kind. The names are invented.  0x15a160
    AActor *FindSpecialEdge(INT TriangleA, INT &Type);
    // The zone that a triangle lies in, or -1. ZoneIdx is the zone to try first. The name is invented.  0x15b470
    INT FindZoneOfTriangle(const INT &TriangleIdx, INT ZoneIdx);
};

#endif // CAMPAIGN_NAVIGATION_NAV_MESH_H
