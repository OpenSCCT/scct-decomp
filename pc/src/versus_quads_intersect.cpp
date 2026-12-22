// versus_quads_intersect.cpp -- whether two flat quadrilaterals touch, by separating axes
//
// The compiler orders the operands of a product itself; the order follows the shape of the whole
// function, so the parentheses in FVector::SizeSquared are part of the match.
#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FLOAT SizeSquared() const { return (X * X) + (Y * Y) + (Z * Z); }
};

// The range of four points along an axis (0x510f0), defined here so that the link gives it the
// convention of the executable. It is compared on its own elsewhere.
__declspec(noinline) void ProjectPoints_510f0(const FVector &Axis, const FVector *Points,
                                              FLOAT &Min, FLOAT &Max)
{
    FLOAT Dots[4];
    Dots[0] = Points[0] | Axis;
    Dots[1] = Points[1].X * Axis.X + Points[1].Y * Axis.Y + Points[1].Z * Axis.Z;
    Dots[2] = Points[2].X * Axis.X + Points[2].Y * Axis.Y + Points[2].Z * Axis.Z;
    Dots[3] = Points[3] | Axis;
    Max = Min = Dots[0];
    for (INT i = 1; i < 4; i++) {
        if (Dots[i] < Min)
            Min = Dots[i];
        else if (Dots[i] > Max)
            Max = Dots[i];
    }
}

// Whether the quadrilaterals A and B touch
UBOOL QuadsIntersect(const FVector *A, const FVector *B)
{
    FLOAT MinA, MaxA, MinB, MaxB;
    FVector Axis;
    INT a, b;

    FVector EdgesA[4] = { A[1] - A[0], A[2] - A[1], A[3] - A[2], A[0] - A[3] };

    // The plane of A must cut B.
    FVector NormalA = EdgesA[0] ^ EdgesA[1];
    FLOAT DistA = NormalA | A[0];
    ProjectPoints_510f0(NormalA, B, MinB, MaxB);
    if (DistA < MinB || DistA > MaxB)
        return 0;

    FVector EdgesB[4] = { B[1] - B[0], B[2] - B[1], B[3] - B[2], B[0] - B[3] };

    FVector NormalB = EdgesB[0] ^ EdgesB[1];
    FVector Cross = NormalA ^ NormalB;
    if (Cross.SizeSquared() >= (NormalA.SizeSquared() * NormalB.SizeSquared() * 1.e-6f)) {
        // The plane of B must cut A.
        FLOAT DistB = NormalB | B[0];
        ProjectPoints_510f0(NormalB, A, MinA, MaxA);
        if (DistB < MinA || DistB > MaxA)
            return 0;

        for (b = 0; b < 4; b++) {
            for (a = 0; a < 4; a++) {
                Axis = EdgesA[a] ^ EdgesB[b];
                ProjectPoints_510f0(Axis, A, MinA, MaxA);
                ProjectPoints_510f0(Axis, B, MinB, MaxB);
                if (MaxA < MinB || MaxB < MinA)
                    return 0;
            }
        }
    } else {
        // Parallel planes: only the edges within the plane can separate them.
        for (a = 0; a < 4; a++) {
            Axis = NormalA ^ EdgesA[a];
            ProjectPoints_510f0(Axis, A, MinA, MaxA);
            ProjectPoints_510f0(Axis, B, MinB, MaxB);
            if (MaxA < MinB || MaxB < MinA)
                return 0;
        }
        for (b = 0; b < 4; b++) {
            Axis = NormalB ^ EdgesB[b];
            ProjectPoints_510f0(Axis, A, MinA, MaxA);
            ProjectPoints_510f0(Axis, B, MinB, MaxB);
            if (MaxA < MinB || MaxB < MinA)
                return 0;
        }
    }
    return 1;
}
