// polygon_splitting.cpp -- planes that cut a polygon of the editor in two
#include "polygon.h"

// FPoly::SplitWithPlane: where the polygon lies beside a plane. Cuts it in two when it lies on both sides and the
// caller wants the parts. The name is invented.
INT FPoly::SplitWithPlane(const FVector &InBase, const FVector &InNormal, FPoly *FrontPoly, FPoly *BackPoly,
                          INT VeryPrecise) const
{
    FVector Intersection;
    FLOAT Dist = 0.0f, MaxDist = 0.0f, MinDist = 0.0f;
    INT Status, PrevStatus = VERTEX_None;
    FLOAT Thresh;
    INT i, j;

    if (VeryPrecise)
        Thresh = THRESH_SPLIT_POLY_PRECISELY;
    else
        Thresh = THRESH_SPLIT_POLY_WITH_PLANE;

    for (i = 0; i < NumVertices; i++) {
        Dist = FPointPlaneDist(Vertex[i], InBase, InNormal);
        if (i == 0 || Dist > MaxDist)
            MaxDist = Dist;
        if (i == 0 || Dist < MinDist)
            MinDist = Dist;
        if (Dist > Thresh)
            PrevStatus = VERTEX_Front;
        else if (Dist < -Thresh)
            PrevStatus = VERTEX_Back;
    }
    if (MaxDist < Thresh && MinDist > -Thresh)
        return SP_Coplanar;
    else if (MaxDist < Thresh)
        return SP_Back;
    else if (MinDist > -Thresh)
        return SP_Front;
    else if (!FrontPoly)
        return SP_Split;
    *FrontPoly = *this;
    FrontPoly->PolyFlags |= POLYFLAG_EdgeCut;
    FrontPoly->NumVertices = 0;
    *BackPoly = *this;
    BackPoly->PolyFlags |= POLYFLAG_EdgeCut;
    BackPoly->NumVertices = 0;
    j = NumVertices - 1;
    for (i = 0; i < NumVertices; i++) {
        FLOAT PrevDist = Dist;
        Dist = FPointPlaneDist(Vertex[i], InBase, InNormal);
        if (Dist > Thresh)
            Status = VERTEX_Front;
        else if (Dist < -Thresh)
            Status = VERTEX_Back;
        else
            Status = PrevStatus;
        if (Status != PrevStatus) {
            if (Dist >= -Thresh && Dist < Thresh) {
                // This corner lies on the plane.
                if (PrevStatus == VERTEX_Front) {
                    FrontPoly->Vertex[FrontPoly->NumVertices++] = Vertex[i];
                    BackPoly->Vertex[BackPoly->NumVertices++] = Vertex[i];
                } else {
                    BackPoly->Vertex[BackPoly->NumVertices++] = Vertex[i];
                    FrontPoly->Vertex[FrontPoly->NumVertices++] = Vertex[i];
                }
            } else if (PrevDist >= -Thresh && PrevDist < Thresh) {
                // The corner before it does.
                if (Status == VERTEX_Front) {
                    FrontPoly->Vertex[FrontPoly->NumVertices++] = Vertex[j];
                    FrontPoly->Vertex[FrontPoly->NumVertices++] = Vertex[i];
                } else {
                    BackPoly->Vertex[BackPoly->NumVertices++] = Vertex[j];
                    BackPoly->Vertex[BackPoly->NumVertices++] = Vertex[i];
                }
            } else {
                Intersection = FLinePlaneIntersection(Vertex[j], Vertex[i], InBase, InNormal);
                if (PrevStatus == VERTEX_Front) {
                    FrontPoly->Vertex[FrontPoly->NumVertices++] = Intersection;
                    BackPoly->Vertex[BackPoly->NumVertices++] = Intersection;
                    BackPoly->Vertex[BackPoly->NumVertices++] = Vertex[i];
                } else {
                    BackPoly->Vertex[BackPoly->NumVertices++] = Intersection;
                    FrontPoly->Vertex[FrontPoly->NumVertices++] = Intersection;
                    FrontPoly->Vertex[FrontPoly->NumVertices++] = Vertex[i];
                }
            }
        } else {
            if (Status == VERTEX_Front)
                FrontPoly->Vertex[FrontPoly->NumVertices++] = Vertex[i];
            else
                BackPoly->Vertex[BackPoly->NumVertices++] = Vertex[i];
        }
        j = i;
        PrevStatus = Status;
    }
    if (FrontPoly->Fix() < 3)
        return SP_Back;
    else if (BackPoly->Fix() < 3)
        return SP_Front;
    else
        return SP_Split;
}

// FPoly::SplitWithPlaneFast: the same for a plane with its distance. The parts get no check, and the side of a corner
// may need some distance to count. The name is from Versus.
INT FPoly::SplitWithPlaneFast(FPlane Plane, FPoly *FrontPoly, FPoly *BackPoly, bool bThreshold) const
{
    INT VertexStatus[MAX_VERTICES];
    INT Front = 0, Back = 0;
    INT i;
    INT *StatusPtr = VertexStatus;
    if (bThreshold) {
        for (i = 0; i < NumVertices; i++) {
            FLOAT Dot = Plane | Vertex[i];
            FLOAT Dist = Dot - Plane.W;
            if (Dist >= 0.0f) {
                *StatusPtr++ = VERTEX_Front;
                if (Dist > THRESH_SPLIT_POLY_WITH_PLANE)
                    Front = 1;
            } else {
                *StatusPtr++ = VERTEX_Back;
                if (Dist < -THRESH_SPLIT_POLY_WITH_PLANE)
                    Back = 1;
            }
        }
    } else {
        for (i = 0; i < NumVertices; i++) {
            if (Plane.PlaneDot(Vertex[i]) >= 0.0f) {
                *StatusPtr++ = VERTEX_Front;
                Front = 1;
            } else {
                *StatusPtr++ = VERTEX_Back;
                Back = 1;
            }
        }
    }
    if (!Front)
        return Back ? SP_Back : SP_Coplanar;
    if (!Back)
        return SP_Front;
    if (FrontPoly) {
        const FVector *V = Vertex;
        const FVector *W = &Vertex[NumVertices - 1];
        INT PrevStatus = VertexStatus[NumVertices - 1];
        FVector *FrontVertex = FrontPoly->Vertex;
        FVector *BackVertex = BackPoly->Vertex;
        INT *StatusPtr = VertexStatus;
        INT NumFront = 0, NumBack = 0;
        for (i = 0; i < NumVertices; i++) {
            INT Status = *StatusPtr++;
            if (Status != PrevStatus) {
                *FrontVertex++ = *BackVertex++ = FLinePlaneIntersection(*W, *V, Plane);
                if (PrevStatus == VERTEX_Front) {
                    *BackVertex++ = *V;
                    NumFront++;
                    NumBack += 2;
                } else {
                    *FrontVertex++ = *V;
                    NumBack++;
                    NumFront += 2;
                }
            } else if (Status == VERTEX_Front) {
                *FrontVertex++ = *V;
                NumFront++;
            } else {
                *BackVertex++ = *V;
                NumBack++;
            }
            PrevStatus = Status;
            W = V++;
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
    return SP_Split;
}

// FPoly::Split: keeps the part in front of a plane and returns its number of corners. A polygon that could get too
// many corners stays as it is when the caller wants no more. The name is from Versus.
INT FPoly::Split(const FVector &InNormal, const FVector &InBase, INT NoOverflow, bool bThreshold)
{
    if (NoOverflow && NumVertices >= MAX_VERTICES - 2) {
        if (SplitWithPlaneFast(FPlane(InBase, InNormal), 0, 0, bThreshold) == SP_Back)
            return 0;
        return NumVertices;
    } else {
        FPoly Front, Back;
        switch (SplitWithPlaneFast(FPlane(InBase, InNormal), &Front, &Back, bThreshold)) {
        case SP_Back:
            return 0;
        case SP_Split:
            *this = Front;
            return NumVertices;
        default:
            return NumVertices;
        }
    }
}
