// versus_skeletal_root_math_link.cpp -- quaternion and inverse math, linked in as context
//
// Never a unit of its own, only ltcg_context: UpdateRootMotion (0xb9c40) takes the register
// conventions of these functions from their bodies. The bodies follow the recorded units in
// versus_vd5_item_0108.cpp, versus_coords_unscaled_inverse.cpp, versus_vd5_item_0017.cpp,
// versus_coords_inverse.cpp, versus_vd3_item_0205.cpp, versus_vd3_item_0212.cpp and
// versus_vd4_item_0202.cpp.
#define VERSUS_COORDS_COPY_INLINE
#include "versus_skeletal_pose_types.h"

extern "C" double __cdecl cos(double);
extern "C" double __cdecl fabs(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(cos, fabs, atan2)

extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;

#define PI 3.1415926535897932f

inline FLOAT Square(FLOAT Value) { return Value * Value; }

inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

inline FLOAT FTriple(const FVector &X, const FVector &Y, const FVector &Z)
{
    return (X.X * (Y.Y * Z.Z - Y.Z * Z.Y)) + (X.Y * (Y.Z * Z.X - Y.X * Z.Z))
         + (X.Z * (Y.X * Z.Y - Y.Y * Z.X));
}

// The same product, as FCoords::Inverse writes it.
inline FLOAT TripleProduct(const FVector &X, const FVector &Y, const FVector &Z)
{
    return X.X * (Y.Y * Z.Z - Y.Z * Z.Y) + X.Y * (Y.Z * Z.X - Y.X * Z.Z)
         + X.Z * (Y.X * Z.Y - Y.Y * Z.X);
}

inline FLOAT FCoords::Determinant() const { return FTriple(XAxis, YAxis, ZAxis); }

// FQuaternionCoords: 0xb2c30.
__declspec(noinline) void FQuaternionCoords(const FQuat &Q, const FVector &InOrigin, FCoords &C)
{
    FLOAT x2 = Q.X + Q.X, y2 = Q.Y + Q.Y, z2 = Q.Z + Q.Z;
    FLOAT xx = Q.X * x2, xy = Q.X * y2, xz = Q.X * z2;
    FLOAT yy = Q.Y * y2, yz = Q.Y * z2, zz = Q.Z * z2;
    FLOAT wx = Q.W * x2, wy = Q.W * y2, wz = Q.W * z2;
    C.XAxis.X = 1.0f - (yy + zz);
    C.YAxis.Y = 1.0f - (xx + zz);
    C.ZAxis.Z = 1.0f - (xx + yy);
    C.XAxis.Y = xy - wz;
    C.YAxis.X = xy + wz;
    C.XAxis.Z = xz + wy;
    C.ZAxis.X = xz - wy;
    C.YAxis.Z = yz - wx;
    C.ZAxis.Y = yz + wx;
    C.Origin = InOrigin;
}

// FCoords::GetInverse (invented name): 0x50580.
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

// FCoords::Inverse: 0x50220.
__declspec(noinline) FCoords FCoords::Inverse() const
{
    FLOAT Div = TripleProduct(XAxis, YAxis, ZAxis);
    if (Div == 0.0f)
        Div = 1.0f;
    FLOAT RDet = 1.0f / Div;
    return FCoords(-(Origin.TransformVectorBy(*this)),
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

// FCoords::Matrix: 0x50830.
__declspec(noinline) FMatrix FCoords::Matrix() const
{
    FMatrix M;
    M.M[0][0] = XAxis.X; M.M[0][1] = YAxis.X; M.M[0][2] = ZAxis.X; M.M[0][3] = 0.f;
    M.M[1][0] = XAxis.Y; M.M[1][1] = YAxis.Y; M.M[1][2] = ZAxis.Y; M.M[1][3] = 0.f;
    M.M[2][0] = XAxis.Z; M.M[2][1] = YAxis.Z; M.M[2][2] = ZAxis.Z; M.M[2][3] = 0.f;
    M.M[3][0] = -Origin | XAxis;
    M.M[3][1] = -Origin | YAxis;
    M.M[3][2] = -Origin | ZAxis;
    M.M[3][3] = 1.f;
    return M;
}

FLOAT FSheerSnap(FLOAT Sheer);                              // 0x86560

// FCoords::operator*: 0x92d00, 0x862a0, 0x40f40 and 0x86360.
__declspec(noinline) FCoords FCoords::operator*(const FCoords &Coords) const
{
    return FCoords(*this) *= Coords;
}

__declspec(noinline) FCoords FCoords::operator*(const FVector &Point) const
{
    return FCoords(*this) *= Point;
}

__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}

__declspec(noinline) FCoords FCoords::operator*(const FScale &Scale) const
{
    return FCoords(*this) *= Scale;
}

// FCoords::operator*=: 0x40d90.
__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, +S, 0.f), FVector(-S, +C, 0.f), GMath_UnitZ);
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, 0.f, +S), GMath_UnitY, FVector(-S, 0.f, +C));
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, +C, -S), FVector(0.f, +S, +C));
    return *this;
}

// FCoords::operator*=: 0x86410.
__declspec(noinline) FCoords &FCoords::operator*=(const FScale &Scale)
{
    FLOAT Sheer = FSheerSnap(Scale.SheerRate);
    FCoords TempCoords = GMath.UnitCoords;
    switch (Scale.SheerAxis) {
    case SHEER_XY: TempCoords.XAxis.Y = Sheer; break;
    case SHEER_XZ: TempCoords.XAxis.Z = Sheer; break;
    case SHEER_YX: TempCoords.YAxis.X = Sheer; break;
    case SHEER_YZ: TempCoords.YAxis.Z = Sheer; break;
    case SHEER_ZX: TempCoords.ZAxis.X = Sheer; break;
    case SHEER_ZY: TempCoords.ZAxis.Y = Sheer; break;
    default: break;
    }
    *this *= TempCoords;
    XAxis *= Scale.Scale;
    YAxis *= Scale.Scale;
    ZAxis *= Scale.Scale;
    Origin.X /= Scale.Scale.X;
    Origin.Y /= Scale.Scale.Y;
    Origin.Z /= Scale.Scale.Z;
    return *this;
}

// FCoords::ApplyPivot: 0x503c0.
__declspec(noinline) FCoords FCoords::ApplyPivot(const FCoords &CoordsB) const
{
    FCoords Temp;
    Temp.Origin = CoordsB.Origin + Origin.TransformVectorBy(CoordsB);
    Temp.XAxis = CoordsB.XAxis.TransformVectorBy(*this);
    Temp.YAxis = CoordsB.YAxis.TransformVectorBy(*this);
    Temp.ZAxis = CoordsB.ZAxis.TransformVectorBy(*this);
    return Temp;
}

// FCoords::operator/=: 0x40ff0.
__declspec(noinline) FCoords &FCoords::operator/=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, C, S), FVector(0.f, -S, C));
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, 0.f, -S), GMath_UnitY, FVector(S, 0.f, C));
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, -S, 0.f), FVector(S, C, 0.f), GMath_UnitZ);
    return *this;
}

// FCoords::operator/: 0x411a0.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}

// FCoords::OrthoRotation: 0x50770.
__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R((INT)((FLOAT)atan2(XAxis.Z, appSqrt((Square(XAxis.X)) + Square(XAxis.Y)))
                     * (32768.f / PI)),
               (INT)((FLOAT)atan2(XAxis.Y, XAxis.X) * (32768.f / PI)), 0);
    INT Pitch = R.Pitch, Yaw = R.Yaw;
    FCoords S = GMath.UnitCoords / R;
    FRotator Out(Pitch, Yaw, (INT)((FLOAT)atan2(ZAxis | S.YAxis, YAxis | S.YAxis)
                                   * (32768.f / PI)));
    return Out;
}

inline INT appTrunc(FLOAT Value) { return (INT)Value; }

// Sine and cosine of half an angle; the sine comes from the cosine.
__forceinline void HalfAngleSinCos(INT Angle, FLOAT &S, FLOAT &C)
{
    FLOAT A = Angle * (PI / 65536.f);
    FLOAT Wrapped = A - appTrunc(A * (1.f / (2.f * PI))) * (2.f * PI);
    C = (FLOAT)cos(A);
    FLOAT Sign;
    if ((FLOAT)fabs(Wrapped) < PI)
        Sign = Wrapped < 0.f ? -1.f : (Wrapped > 0.f ? 1.f : 0.f);
    else
        Sign = -(Wrapped < 0.f ? -1.f : (Wrapped > 0.f ? 1.f : 0.f));
    S = appSqrt(1.f - C * C) * Sign;
}

// RotatorToQuat (descriptive name): 0x52df0.
__declspec(noinline) FQuat RotatorToQuat(const FRotator &R)
{
    FLOAT SY, CY, SP, CP, SR, CR;
    HalfAngleSinCos(R.Yaw, SY, CY);
    HalfAngleSinCos(R.Pitch, SP, CP);
    HalfAngleSinCos(R.Roll, SR, CR);

    FQuat Q;
    Q.X = CY * (CR * SP) + (SR * CP) * SY;
    Q.Y = (CR * CP) * SY - (SR * SP) * CY;
    Q.Z = (SR * CP) * CY - (CR * SP) * SY;
    Q.W = (CR * CP) * CY + (SR * SP) * SY;
    Q.Normalize();
    return Q;
}

// FMatrixToQuat (descriptive name): 0x530c0.
__declspec(noinline) FQuat FMatrixToQuat(const FMatrix &M)
{
    FQuat Q;
    FLOAT Trace = M.M[0][0] + M.M[1][1] + M.M[2][2];
    if (Trace > 0.f) {
        FLOAT S = appSqrt(Trace + 1.f);
        Q.W = 0.5f * S;
        S = 0.5f / S;
        Q.X = (M.M[1][2] - M.M[2][1]) * S;
        Q.Y = (M.M[2][0] - M.M[0][2]) * S;
        Q.Z = (M.M[0][1] - M.M[1][0]) * S;
    } else {
        INT Next[3] = { 1, 2, 0 };
        INT i = 0;
        if (M.M[1][1] > M.M[0][0])
            i = 1;
        if (M.M[2][2] > M.M[i][i])
            i = 2;
        INT j = Next[i];
        INT k = Next[j];
        FLOAT *Components = &Q.X;
        FLOAT S = appSqrt(M.M[i][i] - (M.M[j][j] + M.M[k][k]) + 1.f);
        Components[i] = 0.5f * S;
        S = 0.5f / S;
        Components[3] = (M.M[j][k] - M.M[k][j]) * S;
        Components[j] = (M.M[j][i] + M.M[i][j]) * S;
        Components[k] = (M.M[k][i] + M.M[i][k]) * S;
    }
    Q.Normalize();
    return Q;
}

// AlignFQuatWith: 0x4f9c0.
__declspec(noinline) void AlignFQuatWith(FQuat &Quat, const FQuat &Other)
{
    FLOAT Minus = Square(Quat.X - Other.X) + Square(Quat.Y - Other.Y)
                + Square(Quat.Z - Other.Z) + Square(Quat.W - Other.W);
    FLOAT Plus = Square(Quat.X + Other.X) + Square(Quat.Y + Other.Y)
               + Square(Quat.Z + Other.Z) + Square(Quat.W + Other.W);
    if (Minus > Plus) {
        Quat.X = -Quat.X;
        Quat.Y = -Quat.Y;
        Quat.Z = -Quat.Z;
        Quat.W = -Quat.W;
    }
}

// Retail also calls these two from objects built without link-time code generation.
FCoords &(FCoords::*GCoordsDivide)(const FRotator &) = &FCoords::operator/=;
FCoords (FCoords::*GCoordsOver)(const FRotator &) const = &FCoords::operator/;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_RootMath(FScale *S, FVector *V, FCoords *C, FQuat *Q, FMatrix *M, FRotator *R)
{
    Escape(&GMath);
    FQuaternionCoords(Q[0], C[0].XAxis, C[0]);
    C[1] = C[2].GetInverse();
    C[7] = C[8] * C[9];
    C[10] = C[11] * V[0];
    C[12] = C[13] * R[2];
    C[14] = C[15] * S[0];
    C[16] = C[17].ApplyPivot(C[18]);
    C[19] = C[20] / R[3];
    C[3] = C[4].Inverse();
    M[0] = C[5].Matrix();
    R[0] = C[6].OrthoRotation();
    Q[1] = RotatorToQuat(R[1]);
    Q[2] = FMatrixToQuat(M[1]);
    AlignFQuatWith(Q[3], Q[4]);
}
