// interpolation.cpp -- moving a value, an angle or a vector towards a target; a matrix as a
// quaternion
//
// Core math helpers (UnMath): matrix to quaternion, rotation-unit and float constant-rate
// interpolation, vector constant-rate move, perpendicular axes.

#include "core_math.h"

template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// FMatrixToQuat
FQuat FMatrixToQuat(const FMatrix &M)
{
    FQuat Q;
    FLOAT Trace = M.M[0][0] + M.M[1][1] + M.M[2][2];
    if (Trace > 0.f)
    {
        FLOAT S = appSqrt(Trace + 1.f);
        Q.W = 0.5f * S;
        S = 0.5f / S;
        Q.X = (M.M[1][2] - M.M[2][1]) * S;
        Q.Y = (M.M[2][0] - M.M[0][2]) * S;
        Q.Z = (M.M[0][1] - M.M[1][0]) * S;
    }
    else
    {
        INT Next[3] = { 1, 2, 0 };
        INT i = 0;
        if (M.M[1][1] > M.M[0][0])
            i = 1;
        if (M.M[2][2] > M.M[i][i])
            i = 2;
        INT j = Next[i];
        INT k = Next[j];
        FLOAT *Qt = &Q.X;
        FLOAT S = appSqrt(M.M[i][i] - (M.M[j][j] + M.M[k][k]) + 1.f);
        Qt[i] = 0.5f * S;
        S = 0.5f / S;
        Qt[3] = (M.M[j][k] - M.M[k][j]) * S;
        Qt[j] = (M.M[j][i] + M.M[i][j]) * S;
        Qt[k] = (M.M[k][i] + M.M[i][k]) * S;
    }
    Q.Normalize();
    return Q;
}

// FixedTurnTo: turns a 16-bit rotation component toward Desired by at most Rate.
INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current)
{
    Current &= 0xFFFF;
    Desired &= 0xFFFF;
    INT Result = 0;
    if (Current == Desired)
        Result = Current;
    if (Current > Desired)
    {
        INT Delta = Current - Desired;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
    }
    else if (Desired > Current)
    {
        INT Delta = Desired - Current;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
    }
    return Result & 0xFFFF;
}

// FInterpConstantTo: move Current toward Target by at most DeltaTime * Speed.
FLOAT FInterpConstantTo(FLOAT Current, FLOAT Target, FLOAT DeltaTime, FLOAT Speed)
{
    FLOAT MaxStep = DeltaTime * Speed;
    FLOAT Delta = Clamp(Target - Current, -MaxStep, MaxStep);
    return Delta + Current;
}

// VInterpConstantTo
FVector VInterpConstantTo(const FVector &Current, const FVector &Target, FLOAT DeltaTime, FLOAT Speed)
{
    FLOAT MaxStep = DeltaTime * Speed;
    FLOAT DX = Target.X - Current.X;
    FLOAT DY = Target.Y - Current.Y;
    FLOAT DZ = Target.Z - Current.Z;
    FLOAT Dist = appSqrt((DX * DX + DZ * DZ) + DY * DY);
    if (Dist > MaxStep)
    {
        FLOAT Scale = MaxStep / Dist;
        DX *= Scale; DY *= Scale; DZ *= Scale;
    }
    return FVector(Current.X + DX, Current.Y + DY, Current.Z + DZ);
}

void Driver_530c0(FQuat *Out, const FMatrix *M) { *Out = FMatrixToQuat(*M); }
INT Driver_53200(INT D, FLOAT R, INT C) { return FixedTurnTo(D, R, C); }
void Driver_53310(FVector *Out, const FVector *C, const FVector *T, FLOAT A, FLOAT B) { *Out = VInterpConstantTo(*C, *T, A, B); }
