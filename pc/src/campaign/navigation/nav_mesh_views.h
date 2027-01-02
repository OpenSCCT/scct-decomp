// nav_mesh_views.h -- UENavMesh with all the members that its own functions show
// The class name and its size come from the class registration. The names UENavTable and UECoverTable are the tags of
// the two tables in memory. The names of the other types, the members and the methods are invented: the scripts declare
// none. Include this header in place of nav_mesh.h, never beside it.
#ifndef CAMPAIGN_NAVIGATION_NAV_MESH_H
#define CAMPAIGN_NAVIGATION_NAV_MESH_H

#include "../core/containers.h"
#include "../object/object.h"
#include "../math/core_math.h"

class AActor;
class ULevel;
class UModel;
struct FCheckResult;

// The version that the parts of a mesh carry when they are saved.
enum { NAV_PART_VERSION = 16 };

// VIEW: part of FNavTriangle, to be joined with navigation/nav_mesh.h
// One triangle: 0x3c bytes.
struct FNavTriangle {
    INT Vertices[3];
    INT Neighbors[3];       // 0xc: the triangles behind the three sides, or -1
    FVector Center;         // 0x18
    UBOOL bEnabled;         // 0x24
    INT bCrouchOnly;        // 0x28
    DWORD Flags;            // 0x2c; 4: a door or the like stands on the way to the next triangle
    INT Version;            // 0x30
    DWORD SubNavMeshMask;   // 0x34: one bit for each switched-off part
    BYTE ZoneNumber;        // 0x38: of the level
    BYTE unk_39[3];

    FNavTriangle();
    FLOAT DistanceTo(const FNavTriangle &Other) const;
};

// FNavTriangle::FNavTriangle: a triangle without neighbours that characters can use. The name is invented.
inline FNavTriangle::FNavTriangle()
{
    for (INT i = 0; i < 3; i++)
        Vertices[i] = 0;
    for (INT j = 0; j < 3; j++)
        Neighbors[j] = -1;
    Center = GDefaultVector;
    bEnabled = 1;
    bCrouchOnly = 0;
    Flags = 0;
    SubNavMeshMask = 0;
    ZoneNumber = 255;
}

// A side of a triangle that a way passes: 0x10 bytes.
struct FNavEdge {
    INT VertexA;
    INT VertexB;
    INT Triangle;
    bool bBorder;           // no triangle lies behind it

    FNavEdge() {}
    FNavEdge(INT InVertexA, INT InVertexB, bool bInBorder);
    FNavEdge(INT InVertexA, INT InVertexB, bool bInBorder, INT InTriangle);
    FNavEdge(const FNavEdge &Other);
    void Set(INT InVertexA, INT InVertexB, bool bInBorder, INT InTriangle);
    UBOOL HasVertex(INT Vertex) const;
    bool Join(FNavEdge &Next) const;
};

// A named part of a mesh that can be switched: 0x14 bytes.
struct FSubNavMesh {
    FName Name;
    TArray<INT> Triangles;  // 0x4: for each triangle of the mesh whether it belongs to the part
    INT Version;            // 0x10

    FSubNavMesh() {}
};

// A zone of a mesh: 0x1c bytes.
struct FNavZone {
    INT Version;
    TArray<INT> Triangles;  // 0x4
    TArray<INT> Borders;    // 0x10: triangles of other zones that touch it
};

// A way from one triangle to another that an actor makes possible, such as a door or a ladder: 0x10 bytes.
struct FSpecialEdge {
    AActor *Actor;
    INT Triangles[2];
    INT Version;            // 0xc

    FSpecialEdge();
};

// A triangle that the search for a way has reached. The part behind the members is not known.
struct FNavSearchNode {
    INT Triangle;
    FLOAT unk_4;
    FLOAT unk_8;
    FNavSearchNode *Parent; // 0xc: the triangle from which this one was reached
};

// VIEW: part of UENavMesh, to be joined with navigation/nav_mesh.h
// Engine.ENavMesh: 0x29c bytes, 24 virtual functions (table at 0x110d7838)
class UENavMesh : public UObject {
public:
    AActor *Owner;                              // 0x28: the actor in the level that holds the mesh
    INT CoverTableSize;                         // 0x2c, in bytes
    INT Version;                                // 0x30
    INT unk_34;
    BYTE *NavTable;                             // 0x38, of CoverTableSize bytes too
    BYTE *CoverTable;                           // 0x3c: two bits for each pair of triangles
    TArrayNoInit<BYTE *> NavTables;             // 0x40: one for each part of the mesh
    INT NumNavTables;                           // 0x4c
    TArrayNoInit<FVector> Vertices;             // 0x50
    BYTE unk_5c[0xc];
    TArrayNoInit<FNavTriangle> Triangles;       // 0x68
    TArrayNoInit<FNavTriangle> Triangles74;     // 0x74
    TArrayNoInit<void *> SearchNodes;           // 0x80
    BYTE unk_8c[0x10];
    TArrayNoInit<_WORD> unk_9c;
    TArrayNoInit<_WORD> TriangleWords;          // 0xa8: the vertices of the triangles, three for each
    BYTE unk_b4[0xc];
    TArrayNoInit<INT> unk_c0;
    TArrayNoInit<INT> unk_cc;
    // The sides without a neighbour, three numbers for each: two vertices and flags.
    TArrayNoInit<INT> Borders;                  // 0xd8
    TArrayNoInit<INT> unk_e4;
    TArrayNoInit<INT> SoldierBorders;           // 0xf0, for soldiers
    TArrayNoInit<INT> unk_fc;
    TArrayNoInit<INT> unk_108;
    BYTE unk_114[0xc];
    TArrayNoInit<FSubNavMesh> SubNavMeshes;     // 0x120
    BYTE unk_12c[0x18];
    INT unk_144;
    INT unk_148;
    INT unk_14c;
    BYTE unk_150[0x20];
    FLOAT unk_170;
    TArrayNoInit<INT> BlockedSides;             // 0x174: two vertices for each side on which something stands
    TArrayNoInit<INT> BlockedTriangles;         // 0x180
    TArrayNoInit<INT> unk_18c;
    BYTE unk_198[0x18];
    TArrayNoInit<FNavZone> Zones;               // 0x1b0
    TArrayNoInit<FSpecialEdge> SpecialEdges;    // 0x1bc
    BYTE unk_1c8[0x38];
    UBOOL bNavTables;                           // 0x200
    BYTE unk_204[0xc];
    TArrayNoInit<INT> OpenSides;                // 0x210: pairs of triangles that touch without being neighbours
    BYTE unk_21c[0x80];

    virtual void Destroy();                     // 0x15f800
    virtual void Serialize(FArchive &Ar);       // 0x169f10

    // Finds the triangle at a location, or -1, and the point on it.                                0x158010
    void FindTriangle(FName SubNavMesh, const FVector &Location, INT &Triangle, FVector &Point, INT Guess,
        UBOOL bUnknown6, UBOOL bUnknown7, UBOOL bUnknown8, DWORD Flags);
    // Finds the triangle nearest to a location and the point on it.                                0x15c380
    void FindNearestTriangle(FName SubNavMesh, const FVector &Location, INT &Triangle, FVector *Point,
        DWORD Flags, INT Guess, UBOOL bUnknown6, UBOOL bUnknown7);
    INT FindSubNavMesh(FName Name);                                                                 // 0x157fd0
    void UpdateSubNavMeshMasks();                                                                   // 0x157ce0
    void CreateCoverTable();                                                                        // 0x157da0
    void SetCover(_WORD TriangleA, _WORD TriangleB, BYTE Value);                                    // 0x157e00
    void GetCover(_WORD TriangleA, _WORD TriangleB, _WORD &Value);                                  // 0x157e60
    void ComputeCenters();                                                                          // 0x157eb0
    UBOOL FindSharedEdge(INT TriangleA, INT TriangleB, INT *Edge);                                  // 0x158900
    INT FindTriangleOfEdge(INT VertexA, INT VertexB);                                               // 0x1589f0
    void OrientTriangles();                                                                         // 0x158ac0
    void EnableTriangles();                                                                         // 0x158b60
    UBOOL FindPointOnTriangle(const FVector &Location, const INT &TriangleIdx, FVector &Point);     // 0x158cb0
    FLOAT GetBorderLength(TArray<FNavEdge *> &Edges);                                               // 0x158ff0
    UBOOL IsWayBlocked(const FVector &Start, const FVector &End, const FVector &Extent, FCheckResult *Hit); // 0x159530
    void GetTriangleNormal(INT TriangleIdx, FVector &Normal);                                       // 0x15a010
    AActor *FindSpecialEdge(INT TriangleA, INT &TriangleB);                                         // 0x15a160
    void CollectLeaves(UModel *Model, TArray<INT> &Leaves);                                         // 0x15a1e0
    void FreeSearchNodes();                                                                         // 0x15a700
    void FindZoneNumbers();                                                                         // 0x15aee0
    INT FindZoneOfTriangle(const INT &TriangleIdx, INT ZoneIdx);                                    // 0x15b470
    UBOOL AreNeighbors(const INT &TriangleA, const INT &TriangleB);                                 // 0x15b510
    void CloseOthers(TArray<FNavTriangle> &List, FName SubNavMesh, TArray<INT> *Closed);             // 0x15c2c0
    INT AddVertex(const FVector &Vertex);                                                           // 0x15c990
    FVector GetPointNearSharedEnd(const FVector *OtherEdge, const FVector *Edge);                   // 0x158bc0
    FLOAT GetWayPoints(const FVector &Start, const FVector &End, TArray<INT> &Way, TArray<FVector> &Points,
        INT MaxPoints);                                                                             // 0x15d940
    void FindBlockedOpenSides(ULevel *Level);                                                         // 0x15db10
    void FindBlockedTriangles(UBOOL bOnlyCheck);                                                    // 0x15df40
    void MergeCover(const TArray<INT> &From, TArray<INT> &Cover);                                   // 0x15d840
    void GetWay(TArray<INT> &Way, const FNavSearchNode *Last);                                      // 0x160610
    void AddTriangle(INT VertexA, INT VertexB, INT VertexC);                                        // 0x160720
    void AddTriangles(INT Unused);                                                                  // 0x1607a0
    void CollectOpenBorders();                                                                      // 0x15e4e0
};

#endif // CAMPAIGN_NAVIGATION_NAV_MESH_H
