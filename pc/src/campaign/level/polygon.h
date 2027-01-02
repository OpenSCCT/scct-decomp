// polygon.h -- FPoly with its functions, a convex polygon of the editor
//
// VIEW: part of FPoly, to be joined with model.h. It takes the place of that definition. The names of the functions
// are those that Versus uses or invented, the members are those of model.h.
#ifndef CAMPAIGN_LEVEL_POLYGON_H
#define CAMPAIGN_LEVEL_POLYGON_H

#include "../core/archive.h"
#include "../core/app_memory.h"
#include "../materials/material.h"
#include "../math/core_math.h"

// How close two points are to be one (0x6f410), how far a point may be off a plane (0x6fa80, 0x70280), and how close
// two unit vectors are to be one (0x715e0). The names are invented.
#define THRESH_POINTS_ARE_SAME 0.002f
#define THRESH_SPLIT_POLY_WITH_PLANE 0.25f
#define THRESH_SPLIT_POLY_PRECISELY 0.01f
#define THRESH_NORMALS_ARE_SAME 0.0001f

#define POLYFLAG_EdgeCut 0x80000000         // a plane has cut it, the name is invented

// Where a polygon lies beside a plane. The names are invented.
enum ESplitType {
    SP_Coplanar,
    SP_Front,
    SP_Back,
    SP_Split
};

// On which side a corner lies. The names are invented.
enum {
    VERTEX_Front,
    VERTEX_Back,
    VERTEX_None
};

UBOOL FPointsAreSame(const FVector &P, const FVector &Q);                               // 0x6f410
FVector FLinePlaneIntersection(const FVector &Point1, const FVector &Point2, const FPlane &Plane);  // 0x6f580
UBOOL FPointsAreNear(const FVector &Point1, const FVector &Point2, FLOAT Dist);         // 0x71480

// FPointPlaneDist: how far a point lies in front of the plane through another point. The name is invented.
inline FLOAT FPointPlaneDist(const FVector &Point, const FVector &PlaneBase, const FVector &PlaneNormal)
{
    return (Point - PlaneBase) | PlaneNormal;
}

// How the points and the directions of a model turn, 0x60 bytes (0x81ad0). The name is from Versus.
class FModelCoords {
public:
    FCoords PointXform;                 // 0x00
    FCoords VectorXform;                // 0x30
};

// A polygon of the editor, 0x1a0 bytes.
class FPoly {
public:
    enum { MAX_VERTICES = 16 };

    FVector    Base;                    // 0x000
    FVector    Normal;                  // 0x00c
    FVector    TextureU;                // 0x018
    FVector    TextureV;                // 0x024
    FVector    Vertex[MAX_VERTICES];    // 0x030
    DWORD      PolyFlags;               // 0x0f0
    UObject   *Actor;                   // 0x0f4
    UMaterial *Material;                // 0x0f8
    FName      ItemName;                // 0x0fc
    INT        NumVertices;             // 0x100
    INT        iLink;                   // 0x104, -1 at first
    INT        iBrushPoly;              // 0x108, -1 at first
    INT        unk_10c;                 // -1 at first
    BYTE       unk_110[0x58];
    INT        unk_168[3];              // one value for each corner of a triangle
    BYTE       unk_174[0x28];
    INT        unk_19c;

    void Init();                                                                        // 0x6f6e0
    void SplitInHalf(FPoly *OtherHalf);                                                 // 0x6f270
    UBOOL IsBackfaced(const FVector &Point) const;                                      // 0x6f630
    void Reverse();                                                                     // 0x6f720
    void InsertVertex(INT Index, FVector InVertex);                                     // 0x71da0
    INT Fix();                                                                          // 0x6f890
    FLOAT Area();                                                                       // 0x6f950
    INT SplitWithPlane(const FVector &InBase, const FVector &InNormal, FPoly *FrontPoly, FPoly *BackPoly,
                       INT VeryPrecise) const;                                          // 0x6fa80
    INT SplitWithPlaneFast(FPlane Plane, FPoly *FrontPoly, FPoly *BackPoly, bool bThreshold) const;     // 0x70280
    void Transform(const FModelCoords &Coords, const FVector &PreSubtract, const FVector &PostAdd,
                   FLOAT Orientation);                                                  // 0x70a70
    INT CalcNormal(UBOOL bSilent = 0);                                                  // 0x70960
    UBOOL OnPoly(FVector InVertex);                                                     // 0x70dc0
    FVector GetTextureSize();                                                           // 0x70ef0
    UBOOL OnPlane(FVector InVertex);                                                    // 0x70f60
    INT Split(const FVector &InNormal, const FVector &InBase, INT NoOverflow, bool bThreshold);         // 0x70fe0
    INT Finalize(INT NoError);                                                          // 0x71140
    UBOOL IsCoplanar(const FPoly &Test) const;                                          // 0x714f0
    UBOOL Faces(const FPoly &Test) const;                                               // 0x71c00
    UBOOL IsConvex();                                                                   // 0x715e0
    UBOOL DoesLineIntersect(FVector Start, FVector End, FVector *Intersect = 0);        // 0x71940
    FBox GetBoundingBox(FVector Offset) const;                                          // 0x71ab0
};

#endif // CAMPAIGN_LEVEL_POLYGON_H
