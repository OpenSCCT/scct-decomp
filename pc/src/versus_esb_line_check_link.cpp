// versus_esb_line_check_link.cpp -- the functions the soft body line checks call, for their link
#include "versus_engine_math.h"

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &P) const;
};

struct FBox {
    FVector Min;
    FVector Max;
};

class AActor {
public:
    FMatrix &LocalToWorld(FMatrix &Result) const;

    BYTE unk_00[0x80];
    FVector Location;
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;
    FVector PrePivot;
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;
    BYTE unk_ec[0x23c - 0xec];
    FLOAT DrawScale;
};

__declspec(dllimport) extern const FVector GMath_Zero;

inline const FLOAT &Component(const FVector &V, INT i) { return (&V.X)[i]; }
inline FLOAT Abs(FLOAT A) { return A >= 0.f ? A : -A; }

// 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0x9e5b0
FMatrix &AActor::LocalToWorld(FMatrix &Result) const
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

// 0x52000
UBOOL RayTriangleIntersect_52000(const FVector &Origin, const FVector &Dir,
                                 const FVector &A, const FVector &B, const FVector &C,
                                 const FVector &Normal, FLOAT &T, FLOAT &U, FLOAT &V)
{
    FLOAT Denom = Dir | Normal;
    if (Denom > -0.0001f && Denom < 0.0001f)
        return 0;
    T = ((Normal | A) - (Origin | Normal)) / Denom;
    if (T < 0.f)
        return 0;

    // Project onto the plane that drops the normal's dominant axis.
    FLOAT AX = Abs(Normal.X);
    FLOAT AY = Abs(Normal.Y);
    FLOAT AZ = Abs(Normal.Z);
    INT I0, I1;
    if (AX > AY && AX > AZ) { I0 = 1; I1 = 2; }
    else if (AY > AZ)       { I0 = 2; I1 = 0; }
    else                    { I0 = 0; I1 = 1; }

    FLOAT P0 = T * Component(Dir, I0) + Component(Origin, I0) - Component(A, I0);
    FLOAT P1 = T * Component(Dir, I1) + Component(Origin, I1) - Component(A, I1);
    FLOAT B0 = Component(B, I0) - Component(A, I0);
    FLOAT B1 = Component(B, I1) - Component(A, I1);
    FLOAT C0 = Component(C, I0) - Component(A, I0);
    FLOAT C1 = Component(C, I1) - Component(A, I1);

    if (B0 < -0.0001f || B0 > 0.0001f)
    {
        V = (B0 * P1 - B1 * P0) / (C1 * B0 - C0 * B1);
        if (V < 0.f || V > 1.f)
            return 0;
        U = (P0 - V * C0) / B0;
    }
    else
    {
        V = P0 / C0;
        if (V < 0.f || V > 1.f)
            return 0;
        U = (P1 - V * C1) / B1;
    }
    if (U < 0.f || U + V > 1.f)
        return 0;
    return 1;
}

// 0x149ee0
UBOOL FLineBoxIntersection(const FBox &Box, const FVector &Start, const FVector &End, const FVector &Direction, const FVector &OneOverDirection)
{
    UBOOL Inside = 1;
    FVector Time(0.f, 0.f, 0.f);

    for (INT i = 0; i < 3; i++)
    {
        if ((&Start.X)[i] < (&Box.Min.X)[i])
        {
            if ((&Direction.X)[i] <= 0.f)
                return 0;
            else
            {
                Inside = 0;
                (&Time.X)[i] = ((&Box.Min.X)[i] - (&Start.X)[i]) * (&OneOverDirection.X)[i];
            }
        }
        else if ((&Start.X)[i] > (&Box.Max.X)[i])
        {
            if ((&Direction.X)[i] >= 0.f)
                return 0;
            else
            {
                Inside = 0;
                (&Time.X)[i] = ((&Box.Max.X)[i] - (&Start.X)[i]) * (&OneOverDirection.X)[i];
            }
        }
    }

    if (Inside)
        return 1;

    FLOAT MaxTime = Max(Max(Time.X, Time.Y), Time.Z);
    if (MaxTime >= 0.f && MaxTime <= 1.f)
    {
        FVector Hit = Start + Direction * MaxTime;
        if (Hit.X > Box.Min.X - 0.1f && Hit.X < Box.Max.X + 0.1f &&
            Hit.Y > Box.Min.Y - 0.1f && Hit.Y < Box.Max.Y + 0.1f &&
            Hit.Z > Box.Min.Z - 0.1f && Hit.Z < Box.Max.Z + 0.1f)
            return 1;
    }
    return 0;
}
