// skeletal_aiming_more.cpp -- eases one or two angles toward rest or toward a direction
// The class is a placeholder for USkeletalMeshInstance.

#include "../math/core_math.h"


struct UnnamedClass_bdd60
{
    char unk_0[0x2E0];
    FLOAT Values[10];               // 0x2E0..0x304, decayed in pairs
    FLOAT Scale308;
    char unk_30c[0x310 - 0x30C];
    FLOAT Min310;
    FLOAT Max314;
    FLOAT Min318;
    FLOAT Max31C;
    FVector Dir320;
    FVector Dir32C;
    char unk_338[0x350 - 0x338];
    FLOAT Rate350;
    FLOAT Rate354;

    void DecayPairToZero(FLOAT *X, FLOAT *Y);
    void ApproachAsin_bdf40(FLOAT *Value, FLOAT Scale, FLOAT MaxRate);
    void ApproachDirection_be020(FLOAT *Yaw, FLOAT *Pitch, FLOAT Scale, FLOAT MaxRate);
};

// Moves *Value toward zero by Rate*Scale without overshooting.
void __fastcall DecayToZero_bdd60(FLOAT *Value, UnnamedClass_bdd60 *Owner)
{
    if (*Value > 0.0f)
    {
        FLOAT V = *Value - Owner->Rate354 * Owner->Scale308;
        if (0.0f >= V)
            V = 0.0f;
        *Value = V;
    }
    else if (*Value < 0.0f)
    {
        FLOAT V = Owner->Rate354 * Owner->Scale308 + *Value;
        if (0.0f <= V)
            V = 0.0f;
        *Value = V;
    }
}

extern const FLOAT One_10c109fc;    // 1.0f constant in .rdata
extern "C" double __cdecl asin(double);
extern "C" double __cdecl acos(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(asin, acos, sqrt)

inline FLOAT appAsin(FLOAT A) { return (FLOAT)asin(A); }
inline FLOAT appAcos(FLOAT A) { return (FLOAT)acos(A); }

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

inline FLOAT Abs(FLOAT A)
{
    return (A >= 0.0f) ? A : -A;
}

inline void DecayToZero(FLOAT *Value, FLOAT Step)
{
    if (*Value > 0.0f)
    {
        FLOAT V = *Value - Step;
        if (0.0f >= V)
            V = 0.0f;
        *Value = V;
    }
    else if (*Value < 0.0f)
    {
        FLOAT V = Step + *Value;
        if (0.0f <= V)
            V = 0.0f;
        *Value = V;
    }
}

// Brings two values to zero together: the longer way gets the larger share of the rate.
__declspec(noinline) void UnnamedClass_bdd60::DecayPairToZero(FLOAT *X, FLOAT *Y)
{
    FLOAT RateX = Rate354;
    FLOAT RateY = Rate354;
    if (*X != 0.0f && *Y != 0.0f)
    {
        FLOAT Ratio = *X / *Y;
        if (Abs(Ratio) > One_10c109fc)
            RateY = Abs(Rate354 / Ratio);
        else
            RateX = Abs(Ratio * Rate354);
    }
    DecayToZero(X, RateX * Scale308);
    DecayToZero(Y, RateY * Scale308);
}

// Moves *Value toward the pitch of the view direction, by at most MaxRate a second, and keeps it
// between the vertical limits.
__declspec(noinline) void UnnamedClass_bdd60::ApproachAsin_bdf40(FLOAT *Value, FLOAT Scale, FLOAT MaxRate)
{
    FLOAT Delta = appAsin(Clamp(Dir320.Z, -1.f, 1.f)) * Scale - *Value;
    MaxRate *= Scale308;
    Delta = Clamp(Delta, -MaxRate, MaxRate);
    MaxRate = Scale * Max31C;
    Scale = Scale * Min318;
    *Value = Clamp(Delta + *Value, Scale, MaxRate);
}

// Defined here for the link only.
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return FVector(0.f, 0.f, 0.f);
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// Turns *Yaw and *Pitch toward the view direction, measured from the original one. Both arrive
// together.
__declspec(noinline) void UnnamedClass_bdd60::ApproachDirection_be020(FLOAT *Yaw, FLOAT *Pitch, FLOAT Scale, FLOAT MaxRate)
{
    FLOAT RateYaw = MaxRate;
    FLOAT RatePitch = MaxRate;
    FLOAT DeltaPitch = appAsin(Clamp(Dir320.Z, -1.f, 1.f)) * Scale - *Pitch;

    FVector Base = Dir32C;
    Base.Z = 0.f;
    Base = Base.SafeNormal();
    FVector Heading = Dir320;
    Heading.Z = 0.f;
    Heading = Heading.SafeNormal();

    FLOAT CosAngle = Clamp(Base | Heading, -1.f, 1.f);
    FLOAT Angle = appAcos(CosAngle);
    if ((Base ^ Heading).Z > 0.0f)
        Angle = -Angle;
    FLOAT DeltaYaw = Angle * Scale - *Yaw;

    if (DeltaPitch != 0.0f && DeltaYaw != 0.0f)
    {
        FLOAT Ratio = DeltaYaw / DeltaPitch;
        if (Abs(Ratio) > One_10c109fc)
            RatePitch = Abs(MaxRate / Ratio);
        else
            RateYaw = Abs(Ratio * MaxRate);
    }

    MaxRate = RateYaw * Scale308;
    DeltaYaw = Clamp(DeltaYaw, -MaxRate, MaxRate);
    FLOAT YawMax = Scale * Max314;
    FLOAT YawMin = Scale * Min310;
    *Yaw = Clamp(DeltaYaw + *Yaw, YawMin, YawMax);

    MaxRate = RatePitch * Scale308;
    DeltaPitch = Clamp(DeltaPitch, -MaxRate, MaxRate);
    MaxRate = Scale * Max31C;
    Scale = Scale * Min318;
    *Pitch = Clamp(DeltaPitch + *Pitch, Scale, MaxRate);
}

// Scaffolding for the link, not part of the unit.
void Driver_bddd0(FLOAT *X, UnnamedClass_bdd60 *O, FLOAT *Y)
{
    O->DecayPairToZero(X, Y);
    O->DecayPairToZero(Y, X);
}
void Driver_bdf40(UnnamedClass_bdd60 *O)
{
    O->ApproachAsin_bdf40(&O->Values[2], 0.9f, O->Rate350);
    O->ApproachAsin_bdf40(&O->Values[3], 0.7f, O->Rate350);
}
void Driver_be020(UnnamedClass_bdd60 *O)
{
    O->ApproachDirection_be020(&O->Values[0], &O->Values[1], 0.7f, O->Rate350);
    O->ApproachDirection_be020(&O->Values[4], &O->Values[5], 0.9f, O->Rate350);
}
