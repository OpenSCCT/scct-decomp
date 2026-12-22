// versus_poly_plane_split.cpp -- splitting a polygon by a plane into a front and a back polygon
//
// The function and class names are the ones the recorded caller FPoly::Split (0xe74f0) uses. The
// enums, their members and every local name are invented.
#include "versus_build.h"
#include "versus_level_trace_vector.h"
#include "versus_plane.h"
#include "versus_poly.h"

// What SplitWithPlaneFast returns.
enum EPolySplitResult
{
    PolySplit_OnPlane = 0,
    PolySplit_Front   = 1,
    PolySplit_Back    = 2,
    PolySplit_Crosses = 3
};

enum EVertexSide
{
    VertexSide_Front = 0,
    VertexSide_Back  = 1
};

// A polygon lies on one side unless some vertex is further than this on the other.
#define PLANE_SPLIT_TOLERANCE 0.25f

// FLinePlaneIntersection, 0xe7670: inline in the source, called out of line by the compiler.
inline FVector FLinePlaneIntersection(const FVector &Point1, const FVector &Point2,
    const FPlane &Plane)
{
    return Point1 + (Point2 - Point1)
        * ((Plane.W - (Point1 | Plane)) / ((Point2 - Point1) | Plane));
}

// FPoly::SplitWithPlaneFast, 0xe7200. Without a FrontPoly it only classifies the polygon.
INT FPoly::SplitWithPlaneFast(const FPlane &Plane, FPoly *FrontPoly, FPoly *BackPoly) const
{
    UBOOL bFront = 0;
    UBOOL bBack = 0;
    EVertexSide Sides[MAX_VERTICES];
    EVertexSide *Side = Sides;

    for (INT i = 0; i < NumVertices; i++) {
        FLOAT Dist = Plane.PlaneDot(Vertex[i]);
        if (Dist >= 0.0f) {
            *Side++ = VertexSide_Front;
            if (Dist > PLANE_SPLIT_TOLERANCE)
                bFront = 1;
        } else {
            *Side++ = VertexSide_Back;
            if (Dist < -PLANE_SPLIT_TOLERANCE)
                bBack = 1;
        }
    }

    if (!bFront) {
        if (bBack)
            return PolySplit_Back;
        return PolySplit_OnPlane;
    }
    if (!bBack)
        return PolySplit_Front;

    if (FrontPoly) {
        const FVector *Current = Vertex;
        const FVector *Previous = &Vertex[NumVertices - 1];
        FVector *FrontVertex = FrontPoly->Vertex;
        FVector *BackVertex = BackPoly->Vertex;
        EVertexSide PreviousSide = Sides[NumVertices - 1];
        Side = Sides;
        INT NumFront = 0;
        INT NumBack = 0;

        for (INT j = 0; j < NumVertices; j++) {
            EVertexSide CurrentSide = *Side++;
            if (CurrentSide != PreviousSide) {
                // The edge crosses the plane: both polygons get the crossing point.
                *FrontVertex++ = *BackVertex++ = FLinePlaneIntersection(*Previous, *Current, Plane);
                if (PreviousSide == VertexSide_Front) {
                    *BackVertex++ = *Current;
                    NumFront++;
                    NumBack += 2;
                } else {
                    *FrontVertex++ = *Current;
                    NumBack++;
                    NumFront += 2;
                }
            } else if (CurrentSide == VertexSide_Front) {
                *FrontVertex++ = *Current;
                NumFront++;
            } else {
                *BackVertex++ = *Current;
                NumBack++;
            }
            PreviousSide = CurrentSide;
            Previous = Current++;
        }

        FrontPoly->NumVertices = NumFront;
        FrontPoly->Base = Base;
        FrontPoly->Normal = Normal;
        FrontPoly->PolyFlags = PolyFlags;

        BackPoly->NumVertices = NumBack;
        BackPoly->Base = Base;
        BackPoly->Normal = Normal;
        BackPoly->PolyFlags = PolyFlags;
    }
    return PolySplit_Crosses;
}

// Scaffolding for the link, not part of the unit.
INT Driver_SplitWithPlaneFast(FPoly *Poly, const FPlane &Plane, FPoly *Front, FPoly *Back)
{
    return Poly->SplitWithPlaneFast(Plane, Front, Back);
}
