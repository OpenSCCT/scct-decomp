// polygon.cpp -- the shape of a polygon of the editor: corners, winding, size and box
#include "polygon.h"

// FPoly::SplitInHalf: gives one half of the corners to another polygon. The name is invented.
void FPoly::SplitInHalf(FPoly *OtherHalf)
{
    INT Half = NumVertices / 2;
    *OtherHalf = *this;
    OtherHalf->NumVertices = NumVertices - Half + 1;
    NumVertices = Half + 1;
    for (INT i = 0; i < OtherHalf->NumVertices - 1; i++)
        OtherHalf->Vertex[i] = Vertex[i + Half];
    OtherHalf->Vertex[OtherHalf->NumVertices - 1] = Vertex[0];
    PolyFlags |= POLYFLAG_EdgeCut;
    OtherHalf->PolyFlags |= POLYFLAG_EdgeCut;
}

// FPointsAreSame: whether two points are one for the corners of a polygon. The name is invented.
UBOOL FPointsAreSame(const FVector &P, const FVector &Q)
{
    FLOAT Diff = P.X - Q.X;
    if (Diff > -THRESH_POINTS_ARE_SAME && Diff < THRESH_POINTS_ARE_SAME) {
        Diff = P.Y - Q.Y;
        if (Diff > -THRESH_POINTS_ARE_SAME && Diff < THRESH_POINTS_ARE_SAME) {
            Diff = P.Z - Q.Z;
            if (Diff > -THRESH_POINTS_ARE_SAME && Diff < THRESH_POINTS_ARE_SAME)
                return 1;
        }
    }
    return 0;
}

// FLinePlaneIntersection: where the line through two points meets a plane. The name is that of the function for a
// plane given by a point and a normal.
FVector FLinePlaneIntersection(const FVector &Point1, const FVector &Point2, const FPlane &Plane)
{
    return Point1 + (Point2 - Point1) * ((Plane.W - (Point1 | Plane)) / ((Point2 - Point1) | Plane));
}

// FPoly::IsBackfaced: whether a point lies behind the polygon. The name is invented.
UBOOL FPoly::IsBackfaced(const FVector &Point) const
{
    return ((Point - Base) | Normal) < 0.0f;
}

// FPoly::Init: an empty polygon that belongs to nothing. The name is from Versus.
void FPoly::Init()
{
    appMemset(this, 0, sizeof(*this));
    ItemName = NAME_None;
    iLink = -1;
    iBrushPoly = -1;
    unk_10c = -1;
}

// FPoly::Reverse: turns the polygon round. The name is from Versus.
void FPoly::Reverse()
{
    Normal *= -1.0f;
    INT Half = NumVertices / 2;
    if (NumVertices != 3) {
        for (INT i = 0; i < Half; i++) {
            FVector Temp = Vertex[i];
            Vertex[i] = Vertex[NumVertices - 1 - i];
            Vertex[NumVertices - 1 - i] = Temp;
        }
    } else {
        for (INT i = 0; i < Half; i++) {
            FVector Temp = Vertex[i];
            Vertex[i] = Vertex[NumVertices - 1 - i];
            Vertex[NumVertices - 1 - i] = Temp;
            INT Value = unk_168[i];
            unk_168[i] = unk_168[NumVertices - 1 - i];
            unk_168[NumVertices - 1 - i] = Value;
        }
    }
}

// FPoly::Fix: takes out corners that lie on the one before them. Returns how many are left, 0 when they make no
// polygon. The name is invented.
INT FPoly::Fix()
{
    INT j = 0;
    INT Prev = NumVertices - 1;
    for (INT i = 0; i < NumVertices; i++) {
        if (!FPointsAreSame(Vertex[i], Vertex[Prev])) {
            if (j != i)
                Vertex[j] = Vertex[i];
            Prev = j;
            j++;
        }
    }
    if (j >= 3)
        NumVertices = j;
    else
        NumVertices = 0;
    return NumVertices;
}

// FPoly::Area: twice the area of the polygon, summed up over its triangles. The name is from Versus.
FLOAT FPoly::Area()
{
    FLOAT Sum = 0.0f;
    FVector Side1, Side2;
    Side1 = Vertex[1] - Vertex[0];
    for (INT i = 2; i < NumVertices; i++) {
        Side2 = Vertex[i] - Vertex[0];
        Sum += (Side1 ^ Side2).Size();
        Side1 = Side2;
    }
    return Sum;
}

// FPoly::CalcNormal: sets the normal from the corners. Returns 1 when they lie on one line. The name is invented.
INT FPoly::CalcNormal(UBOOL bSilent)
{
    Normal = GDefaultVector;
    for (INT i = 2; i < NumVertices; i++)
        Normal += (Vertex[i - 1] - Vertex[0]) ^ (Vertex[i] - Vertex[0]);
    if (Normal.SizeSquared() < 0.0001f)
        return 1;
    Normal.Normalize();
    return 0;
}

// FPoly::Transform: turns and moves the polygon. A mirrored one gets its corners in the other order. The name is from
// Versus.
void FPoly::Transform(const FModelCoords &Coords, const FVector &PreSubtract, const FVector &PostAdd, FLOAT Orientation)
{
    TextureU = TextureU.TransformVectorBy(Coords.VectorXform);
    TextureV = TextureV.TransformVectorBy(Coords.VectorXform);
    Base = (Base - PreSubtract).TransformVectorBy(Coords.PointXform) + PostAdd;
    for (INT i = 0; i < NumVertices; i++)
        Vertex[i] = (Vertex[i] - PreSubtract).TransformVectorBy(Coords.PointXform) + PostAdd;
    if (Orientation < 0.0f) {
        INT Half = NumVertices / 2;
        for (i = 0; i < Half; i++) {
            FVector Temp = Vertex[i];
            Vertex[i] = Vertex[NumVertices - 1 - i];
            Vertex[NumVertices - 1 - i] = Temp;
        }
    }
    Normal = Normal.TransformVectorBy(Coords.VectorXform).SafeNormal();
}

// FPoly::GetTextureSize: the size of the material in texels, 256 by 256 without one. The name is from Versus.
FVector FPoly::GetTextureSize()
{
    if (Material)
        return FVector(Material->MaterialUSize(), Material->MaterialVSize(), 0.0f);
    return FVector(256.0f, 256.0f, 0.0f);
}

// FPoly::GetBoundingBox: the box around the corners, moved by an offset. The name is invented.
FBox FPoly::GetBoundingBox(FVector Offset) const
{
    FBox Box(0);
    for (INT i = 0; i < NumVertices; i++)
        Box += Offset + Vertex[i];
    return Box;
}
