// versus_view_frustum.cpp -- corner points, planes and bounding sphere of a view volume (Versus)
#include "versus_view_frustum.h"

// FViewFrustum::Set
void FViewFrustum::Set(const FMatrix &Matrix)
{
    static FPlane ClipVertices[8] = {
        FPlane(1.f, 1.f, 0.f, 1.f),   FPlane(1.f, 1.f, 1.f, 1.f),
        FPlane(-1.f, 1.f, 0.f, 1.f),  FPlane(-1.f, 1.f, 1.f, 1.f),
        FPlane(-1.f, -1.f, 0.f, 1.f), FPlane(-1.f, -1.f, 1.f, 1.f),
        FPlane(1.f, -1.f, 0.f, 1.f),  FPlane(1.f, -1.f, 1.f, 1.f)
    };

    FMatrix InvMatrix;
    InvMatrix = Matrix;
    InvMatrix = InvMatrix.Inverse();
    for (INT VertexIndex = 0; VertexIndex < 8; VertexIndex++) {
        FPlane Projected = InvMatrix.TransformFPlane(ClipVertices[VertexIndex]);
        Vertices[VertexIndex].X = Projected.X / Projected.W;
        Vertices[VertexIndex].Y = Projected.Y / Projected.W;
        Vertices[VertexIndex].Z = Projected.Z / Projected.W;
    }
    // FAKEMATCH: Bounds = FSphere(Vertices, 8). The alias only changes the order of operands below.
    FSphere &Sphere = Bounds;
    Sphere = FSphere(Vertices, 8);

    const FPlane *Row = (const FPlane *)&Matrix;
    Planes[0].X = Row[0].W - Row[0].X;
    Planes[0].Y = Row[1].W - Row[1].X;
    Planes[0].Z = Row[2].W - Row[2].X;
    Planes[0].W = -(Row[3].W - Row[3].X);
    Planes[1].X = Row[0].W + Row[0].X;
    Planes[1].Y = Row[1].W + Row[1].X;
    Planes[1].Z = Row[2].W + Row[2].X;
    Planes[1].W = -(Row[3].X + Row[3].W);
    Planes[2].X = Row[0].W + Row[0].Y;
    Planes[2].Y = Row[1].W + Row[1].Y;
    Planes[2].Z = Row[2].W + Row[2].Y;
    Planes[2].W = -(Row[3].Y + Row[3].W);
    Planes[3].X = Row[0].W - Row[0].Y;
    Planes[3].Y = Row[1].W - Row[1].Y;
    Planes[3].Z = Row[2].W - Row[2].Y;
    Planes[3].W = -(Row[3].W - Row[3].Y);
    Planes[4].X = Row[0].W - Row[0].Z;
    Planes[4].Y = Row[1].W - Row[1].Z;
    Planes[4].Z = Row[2].W - Row[2].Z;
    Planes[4].W = -(Row[3].W - Row[3].Z);
    Planes[5].X = Row[0].Z;
    Planes[5].Y = Row[1].Z;
    Planes[5].Z = Row[2].Z;
    Planes[5].W = -Row[3].Z;

    for (INT PlaneIndex = 0; PlaneIndex < 6; PlaneIndex++) {
        FPlane &Plane = Planes[PlaneIndex];
        FLOAT Size = Plane.Size();
        FLOAT Scale = 1.f / Size;
        Plane.X *= Scale;
        Plane.Y *= Scale;
        Plane.Z *= Scale;
        Plane.W *= Scale;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ViewFrustum(FViewFrustum *Frustum, const FMatrix *Matrix)
{
    Frustum[0].Set(Matrix[0]);
    Frustum[1].Set(Matrix[1]);
}
