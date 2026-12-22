// versus_dynamic_actor_update_link.cpp -- link context for versus_dynamic_actor_update.cpp: copies of
// recorded bodies under the class names of versus_dynamic_actor_types.h. Link-time code generation
// takes each callee's register convention from them. Nothing here is counted.
#include "versus_dynamic_actor_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT appSqrtInline(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT SizeSquared(const FVector &V) { return V.X * V.X + V.Y * V.Y + V.Z * V.Z; }

// The larger of two numbers that are not negative, compared by their bits.
inline FLOAT FloatMax(FLOAT A, FLOAT B)
{
    if (*(DWORD *)&A < *(DWORD *)&B)
        return B;
    return A;
}

inline FLOAT FDistSquared(const FVector &V1, const FVector &V2)
{
    return SizeSquared(V1 - V2);
}

// 0x86830
__declspec(noinline) FBox &FBox::operator+=(const FBox &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = appMin(Min.X, Other.Min.X);
        Min.Y = appMin(Min.Y, Other.Min.Y);
        Min.Z = appMin(Min.Z, Other.Min.Z);
        Max.X = appMax(Max.X, Other.Max.X);
        Max.Y = appMax(Max.Y, Other.Max.Y);
        Max.Z = appMax(Max.Z, Other.Max.Z);
    } else {
        *this = Other;
    }
    return *this;
}

// 0x81b40
__declspec(noinline) void FBox::Init()
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
}

// 0x81ad0
__declspec(noinline) FBox::FBox(const FVector &A, const FVector &B) : Min(A), Max(B)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    *this += A;
    *this += B;
}

// 0x50da0
__declspec(noinline) FBox FBox::TransformBy(const FMatrix &M) const
{
    FBox NewBox;
    for (INT i = 0; i < 2; i++)
        for (INT j = 0; j < 2; j++)
            for (INT k = 0; k < 2; k++)
                NewBox += M.TransformFVector(
                    FVector(GetExtrema(i).X, GetExtrema(j).Y, GetExtrema(k).Z));
    return NewBox;
}

// 0x117db0
__declspec(noinline) FSphere FSphere::TransformBy(const FMatrix &M) const
{
    FVector Center = M.TransformFVector(*this);
    FVector XAxis(M.M[0][0], M.M[0][1], M.M[0][2]);
    FVector YAxis(M.M[1][0], M.M[1][1], M.M[1][2]);
    FVector ZAxis(M.M[2][0], M.M[2][1], M.M[2][2]);
    FLOAT Scale = appSqrtInline(FloatMax(SizeSquared(XAxis),
                                   FloatMax(SizeSquared(YAxis), SizeSquared(ZAxis))));
    return FSphere(Center, Scale * W);
}

// 0x9e5b0
__declspec(noinline) FMatrix &AActor::LocalToWorld(FMatrix &Result) const
{
    FLOAT SR, SP, SY;
    FLOAT CR, CP, CY;
    GMath.SinCos(Rotation.Yaw, &SY, &CY);
    GMath.SinCos(Rotation.Pitch, &SP, &CP);
    GMath.SinCos(Rotation.Roll, &SR, &CR);

    FLOAT LX = Location.X, LY = Location.Y, LZ = Location.Z;
    FLOAT PX = PrePivot.X, PY = PrePivot.Y, PZ = PrePivot.Z;
    FLOAT DX = DrawScale3D.X * DrawScale;
    FLOAT DY = DrawScale3D.Y * DrawScale;
    FLOAT DZ = DrawScale3D.Z * DrawScale;

    FLOAT CPSY = CP * SY, CPCY = CP * CY;
    Result.M[0][0] = CPCY * DX;
    Result.M[0][1] = CPSY * DX;
    Result.M[0][2] = SP * DX;
    Result.M[0][3] = 0.f;
    FLOAT SRSP = SR * SP, SRSPSY = SRSP * SY, CRSY = CR * SY, CRCY = CR * CY, SRCP = SR * CP,
           SRCY = SR * CY, SRCYSP = SRCY * SP;
    Result.M[1][0] = (SRCYSP - CRSY) * DY;
    Result.M[1][1] = (CRCY + SRSPSY) * DY;
    Result.M[1][2] = -(SRCP * DY);
    Result.M[1][3] = 0.f;
    FLOAT SRSY = SR * SY, CRCYSP = CRCY * SP, CRSYSP = CRSY * SP, CRCP = CR * CP;
    Result.M[2][0] = -(CRCYSP + SRSY) * DZ;
    Result.M[2][1] = (SRCY - CRSYSP) * DZ;
    Result.M[2][2] = CRCP * DZ;
    Result.M[2][3] = 0.f;
    Result.M[3][3] = 1.f;
    FLOAT TX = DX * PX, TY = DY * PY, TZ = DZ * PZ;
    Result.M[3][0] = LX - TX * CPCY + (CRSY - SRCYSP) * TY + (CRCYSP + SRSY) * TZ;
    Result.M[3][1] = LY - ((SRCY - CRSYSP) * TZ + (CRCY + SRSPSY) * TY + TX * CPSY);
    Result.M[3][2] = LZ - (TX * SP - TY * SRCP + TZ * CRCP);
    return Result;
}

// 0x114b90
__declspec(noinline) FBox AActor::GetLightBeamBox()
{
    FVector Ext;
    Ext.X = EchelonRange * LightBeamFalloffScale;
    if (LightEffect == 0x16 && NearPlaneRatio < 0.9f)
    {
        FLOAT F = (1.f - NearPlaneRatio) * LightBeamFalloffScale + NearPlaneRatio;
        Ext.Y = F * SpotWidth;
        Ext.Z = F * SpotHeight;
    }
    else
    {
        Ext.Y = SpotWidth;
        Ext.Z = SpotHeight;
    }
    return FBox(FVector(0.f, -Ext.Y, -Ext.Z), Ext);
}

// 0x4ff90 and 0x53af0: the recorded bodies
#include "versus_matrix_determinant.inl"
#include "versus_matrix_inverse.inl"
