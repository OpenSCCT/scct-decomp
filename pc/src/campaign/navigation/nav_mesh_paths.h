// nav_mesh_paths.h -- UENavMesh as the functions see it that turn a way over triangles into points
// The class name and its size come from the class registration. The names of the members and
// methods are invented: the scripts declare none.
#ifndef CAMPAIGN_NAVIGATION_NAV_MESH_PATHS_H
#define CAMPAIGN_NAVIGATION_NAV_MESH_PATHS_H

#include "../object/object.h"
#include "../math/core_math.h"

// VIEW: part of FNavTriangle, to be joined with navigation/nav_mesh.h
// One triangle: 0x3c bytes.
struct FNavTriangle {
    INT Vertices[3];
    INT Neighbors[3];       // 0xc: the triangles behind the three sides, or -1
    FVector Center;         // 0x18
    BYTE unk_24[0x18];
};

// VIEW: part of FNavEdge, to be joined with navigation/nav_mesh_views.h
// A side of a triangle that a way passes: 0x10 bytes.
struct FNavEdge {
    INT VertexA;
    INT VertexB;
    INT Triangle;
    bool bBorder;           // no triangle lies behind it

    FNavEdge() {}
    FNavEdge(INT InVertexA, INT InVertexB, bool bInBorder = false)
    {
        VertexA = InVertexA;
        VertexB = InVertexB;
        bBorder = bInBorder;
        Triangle = -1;
    }
    void Set(INT InVertexA, INT InVertexB, bool bInBorder, INT InTriangle)
    {
        VertexA = InVertexA;
        VertexB = InVertexB;
        bBorder = bInBorder;
        Triangle = InTriangle;
    }
    // Whether Next touches the end of this side. It is turned around when it ends there.
    bool Join(FNavEdge &Next) const
    {
        if (Next.VertexA != VertexB && Next.VertexB != VertexB)
            return false;
        if (VertexB != Next.VertexA)
            Exchange(Next.VertexA, Next.VertexB);
        return true;
    }
    FNavEdge &operator=(const FNavEdge &Other)
    {
        Set(Other.VertexA, Other.VertexB, Other.bBorder, Other.Triangle);
        return *this;
    }
};

// VIEW: part of UENavMesh, to be joined with navigation/nav_mesh.h
// Engine.ENavMesh: 0x29c bytes, 24 virtual functions (table at 0x110d7838)
class UENavMesh : public UObject {
public:
    BYTE unk_28[0x28];
    TArrayNoInit<FVector> Vertices;          // 0x50
    BYTE unk_5c[0xc];
    TArrayNoInit<FNavTriangle> Triangles;    // 0x68
    BYTE unk_74[0x19c];
    TArrayNoInit<INT> OpenSides;             // 0x210: pairs of triangles that touch
    BYTE unk_21c[0x80];

    // The point of a triangle above or below a location, or the nearest one on its sides. 0x158cb0
    UBOOL FindPointOnTriangle(const FVector &Location, const INT &TriangleIdx, FVector &Point);
    // Collects the sides of the triangles of a way that it does not cross, in order.      0x1607f0
    void GetOutline(TArray<INT> &Way, TArray<FNavEdge *> &Outline, TArray<FNavEdge> &Edges);
    // Turns a way over triangles into a short line of points and returns its length.      0x160ab0
    FLOAT StraightenWay(const FVector &Start, const FVector &End, TArray<INT> &Way,
        TArray<FVector> &Points);
};

#endif // CAMPAIGN_NAVIGATION_NAV_MESH_PATHS_H
