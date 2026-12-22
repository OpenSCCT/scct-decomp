// versus_coords_unscaled_inverse.cpp -- the inverse of a coordinate system, by cofactors
//
// The compiler orders the operands of a product itself; the order follows the shape of the whole
// function, so the helpers and the parentheses here are part of the match.
#include "versus_build.h"
#include "unreal_types.h"

struct FCoords;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-() const { return FVector(-X, -Y, -Z); }
};

inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

// The determinant of the matrix with these rows.
inline FLOAT FTriple(const FVector &X, const FVector &Y, const FVector &Z)
{
    return (X.X * (Y.Y * Z.Z - Y.Z * Z.Y)) + (X.Y * (Y.Z * Z.X - Y.X * Z.Z))
         + (X.Z * (Y.X * Z.Y - Y.Y * Z.X));
}

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FLOAT Determinant() const { return FTriple(XAxis, YAxis, ZAxis); }
    FCoords GetInverse() const;
};

void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

// FCoords::GetInverse: unlike FCoords::Inverse (0x50220) it moves the origin by the new axes and
// does not test for a zero determinant. The name is invented.
__declspec(noinline) FCoords FCoords::GetInverse() const
{
    FLOAT RDet = 1.0f / (Determinant());
    FCoords Temp;
    Temp.XAxis = RDet * FVector((YAxis.Y * ZAxis.Z - YAxis.Z * ZAxis.Y),
                                (ZAxis.Y * XAxis.Z - ZAxis.Z * XAxis.Y),
                                (XAxis.Y * YAxis.Z - XAxis.Z * YAxis.Y));
    Temp.YAxis = RDet * FVector((YAxis.Z * ZAxis.X - ZAxis.Z * YAxis.X),
                                (ZAxis.Z * XAxis.X - XAxis.Z * ZAxis.X),
                                (XAxis.Z * YAxis.X - XAxis.X * YAxis.Z));
    Temp.ZAxis = RDet * FVector((YAxis.X * ZAxis.Y - YAxis.Y * ZAxis.X),
                                (ZAxis.X * XAxis.Y - ZAxis.Y * XAxis.X),
                                (XAxis.X * YAxis.Y - XAxis.Y * YAxis.X));
    FVector NewOrigin;
    ASMTransformVector(Temp, -Origin, NewOrigin);
    return FCoords(NewOrigin, Temp.XAxis, Temp.YAxis, Temp.ZAxis);
}

// Scaffolding for the link, not part of the unit.
void Driver_GetInverse(FCoords *Out, const FCoords *In)
{
    *Out = In->GetInverse();
}
