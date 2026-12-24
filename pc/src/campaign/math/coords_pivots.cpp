// coords_pivots.cpp -- FCoords: the inverse of a frame, one frame placed in another and back, its rotation
#include "core_math.h"

// The determinant of the matrix with these rows.
inline FLOAT FTriple(const FVector &X, const FVector &Y, const FVector &Z)
{
    return X.X * (Y.Y * Z.Z - Y.Z * Z.Y) + X.Y * (Y.Z * Z.X - Y.X * Z.Z)
         + X.Z * (Y.X * Z.Y - Y.Y * Z.X);
}

// FCoords::Inverse: the frame that undoes this one, by cofactors
FCoords FCoords::Inverse() const
{
    FLOAT Div = FTriple(XAxis, YAxis, ZAxis);
    if (!Div)
        Div = 1.f;

    FLOAT RDet = 1.f / Div;
    return FCoords(-Origin.TransformVectorBy(*this),
                   RDet * FVector((YAxis.Y * ZAxis.Z - YAxis.Z * ZAxis.Y),
                                  (ZAxis.Y * XAxis.Z - ZAxis.Z * XAxis.Y),
                                  (XAxis.Y * YAxis.Z - XAxis.Z * YAxis.Y)),
                   RDet * FVector((YAxis.Z * ZAxis.X - ZAxis.Z * YAxis.X),
                                  (ZAxis.Z * XAxis.X - XAxis.Z * ZAxis.X),
                                  (XAxis.Z * YAxis.X - XAxis.X * YAxis.Z)),
                   RDet * FVector((YAxis.X * ZAxis.Y - YAxis.Y * ZAxis.X),
                                  (ZAxis.X * XAxis.Y - ZAxis.Y * XAxis.X),
                                  (XAxis.X * YAxis.Y - XAxis.Y * YAxis.X)));
}

// FCoords::ApplyPivot: this frame, relative to CoordsB, in the world. Both must be orthogonal.
FCoords FCoords::ApplyPivot(const FCoords &CoordsB) const
{
    FCoords Temp;
    Temp.Origin = CoordsB.Origin + Origin.TransformVectorBy(CoordsB);
    Temp.XAxis = CoordsB.XAxis.TransformVectorBy(*this);
    Temp.YAxis = CoordsB.YAxis.TransformVectorBy(*this);
    Temp.ZAxis = CoordsB.ZAxis.TransformVectorBy(*this);
    return Temp;
}

// FCoords::PivotInverse: this frame relative to CoordsB
FCoords FCoords::PivotInverse(const FCoords &CoordsB) const
{
    FCoords InvOther = CoordsB.Inverse();
    FCoords Temp;
    Temp.Origin = (Origin - CoordsB.Origin).TransformVectorBy(InvOther);
    FCoords InvThis = Inverse();
    Temp.XAxis = InvThis.XAxis.TransformVectorBy(InvOther);
    Temp.YAxis = InvThis.YAxis.TransformVectorBy(InvOther);
    Temp.ZAxis = InvThis.ZAxis.TransformVectorBy(InvOther);
    return Temp;
}

// FCoords::OrthoRotation: the pitch and yaw of the X axis, then the roll left between the other two
// axes and those of the unit coordinates turned by that pitch and yaw.
FRotator FCoords::OrthoRotation() const
{
    FRotator R((INT)(appAtan2(XAxis.Z, appSqrt(Square(XAxis.X) + Square(XAxis.Y))) * 32768.0 / PI),
               (INT)(appAtan2(XAxis.Y, XAxis.X) * 32768.0 / PI), 0);
    FCoords S = GMath.UnitCoords / R;
    R.Roll = (INT)(appAtan2(ZAxis | S.YAxis, YAxis | S.YAxis) * 32768.0 / PI);
    return R;
}

// FCoords::Matrix: the frame as a matrix that takes a point into it
FMatrix FCoords::Matrix() const
{
    FMatrix M;
    M.M[0][0] = XAxis.X;
    M.M[0][1] = YAxis.X;
    M.M[0][2] = ZAxis.X;
    M.M[0][3] = 0.f;
    M.M[1][0] = XAxis.Y;
    M.M[1][1] = YAxis.Y;
    M.M[1][2] = ZAxis.Y;
    M.M[1][3] = 0.f;
    M.M[2][0] = XAxis.Z;
    M.M[2][1] = YAxis.Z;
    M.M[2][2] = ZAxis.Z;
    M.M[2][3] = 0.f;
    M.M[3][0] = XAxis | -Origin;
    M.M[3][1] = YAxis | -Origin;
    M.M[3][2] = ZAxis | -Origin;
    M.M[3][3] = 1.f;
    return M;
}
