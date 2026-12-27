// skeletal_aiming.cpp -- aims the upper body and the head of a skeletal mesh at a direction
// SetAimMode says where to aim. UpdateAimAngles eases four pairs of angles and two single ones
// every tick: the pair of the mode tracks the direction, the others return to rest.
// ApplyBoneRotations then turns the bones by them. The names of the functions and the members are
// invented.
#include "skeletal_mesh.h"
#include "../math/core_math_functions.h"
#include "../math/min_max.h"

extern "C" double __cdecl asin(double);
extern "C" double __cdecl acos(double);
#pragma intrinsic(asin, acos)

#define DEG_TO_RAD 0.017453f

// The body leans to the side only where it does not look forward or back.
#define MAX_SIDE_COSINE 0.707f

inline FLOAT appAsin(FLOAT A) { return (FLOAT)asin(A); }
inline FLOAT appAcos(FLOAT A) { return (FLOAT)acos(A); }

// Moves an angle toward zero at the rest rate.
void DecayToZero(FLOAT *Value, USkeletalMeshInstance *Owner)
{
    if (*Value > 0.f) {
        FLOAT NewValue = *Value - Owner->RestRate * Owner->AimDeltaTime;
        *Value = 0.f >= NewValue ? 0.f : NewValue;
    } else if (*Value < 0.f) {
        FLOAT NewValue = Owner->RestRate * Owner->AimDeltaTime + *Value;
        *Value = 0.f <= NewValue ? 0.f : NewValue;
    }
}

__forceinline void DecayToZeroRate(FLOAT *Value, FLOAT Rate, USkeletalMeshInstance *Owner)
{
    if (*Value > 0.f) {
        FLOAT NewValue = *Value - Rate * Owner->AimDeltaTime;
        *Value = 0.f >= NewValue ? 0.f : NewValue;
    } else if (*Value < 0.f) {
        FLOAT NewValue = Rate * Owner->AimDeltaTime + *Value;
        *Value = 0.f <= NewValue ? 0.f : NewValue;
    }
}

// Moves two angles toward zero so that both arrive together.
void DecayPairToZero(USkeletalMeshInstance *Owner, FLOAT *A, FLOAT *B)
{
    FLOAT RateA = Owner->RestRate;
    FLOAT RateB = Owner->RestRate;
    if (*A != 0.f && *B != 0.f) {
        FLOAT Ratio = *A / *B;
        if (Abs(Ratio) > 1.f)
            RateB = Abs(Owner->RestRate / Ratio);
        else
            RateA = Abs(Ratio * Owner->RestRate);
    }
    DecayToZeroRate(A, RateA, Owner);
    DecayToZeroRate(B, RateB, Owner);
}

// Moves a pitch toward the pitch of the aim direction.
void USkeletalMeshInstance::TrackPitch(FLOAT Scale, FLOAT *Pitch, FLOAT MaxRate)
{
    FLOAT Delta = appAsin(Clamp(AimViewDir.Z, -1.f, 1.f)) * Scale - *Pitch;
    FLOAT MaxStep = MaxRate * AimDeltaTime;
    Delta = Clamp(Delta, -MaxStep, MaxStep);
    FLOAT High = Scale * AimMaxVertAngle;
    FLOAT Low = Scale * AimMinVertAngle;
    *Pitch = Clamp(Delta + *Pitch, Low, High);
}

// Turns a yaw and pitch pair toward the aim direction, relative to the base direction.
void USkeletalMeshInstance::TrackDirection(FLOAT Scale, FLOAT *Yaw, FLOAT *Pitch, FLOAT MaxRate)
{
    FLOAT RateYaw = MaxRate;
    FLOAT RatePitch = MaxRate;
    FLOAT TargetPitch = appAsin(Clamp(AimViewDir.Z, -1.f, 1.f));
    TargetPitch *= Scale;
    FLOAT DeltaPitch = TargetPitch - *Pitch;
    FVector Base;
    Base = AimOriginalDir;
    Base.Z = 0.f;
    Base = Base.SafeNormal();
    FVector Heading;
    Heading = AimViewDir;
    Heading.Z = 0.f;
    Heading = Heading.SafeNormal();

    FLOAT CosAngle = Clamp(Base | Heading, -1.f, 1.f);
    FLOAT Angle = appAcos(CosAngle);
    if ((Base ^ Heading).Z > 0.f)
        Angle = -Angle;
    FLOAT DeltaYaw = Angle * Scale - *Yaw;

    if (DeltaPitch != 0.f && DeltaYaw != 0.f) {
        FLOAT Ratio = DeltaYaw / DeltaPitch;
        if (Abs(Ratio) > 1.f)
            RatePitch = Abs(MaxRate / Ratio);
        else
            RateYaw = Abs(Ratio * MaxRate);
    }

    FLOAT YawStep = RateYaw * AimDeltaTime;
    DeltaYaw = Clamp(DeltaYaw, -YawStep, YawStep);
    FLOAT High = Scale * AimMaxHoriAngle;
    FLOAT Low = Scale * AimMinHoriAngle;
    *Yaw = Clamp(DeltaYaw + *Yaw, Low, High);

    FLOAT PitchStep = RatePitch * AimDeltaTime;
    DeltaPitch = Clamp(DeltaPitch, -PitchStep, PitchStep);
    FLOAT PitchHigh = Scale * AimMaxVertAngle;
    FLOAT PitchLow = Scale * AimMinVertAngle;
    *Pitch = Clamp(DeltaPitch + *Pitch, PitchLow, PitchHigh);
}

// Tracks the angles of the current mode and lets the others return to rest.
void USkeletalMeshInstance::UpdateAimAngles()
{
    switch (AimMode) {
    case 0:
        DecayPairToZero(this, &AimYaw, &AimPitch);
        DecayToZero(&LeanPitch, this);
        DecayToZero(&LeanRoll, this);
        DecayPairToZero(this, &AimYaw2, &AimPitch2);
        DecayPairToZero(this, &AimYaw3, &AimPitch3);
        DecayPairToZero(this, &AimYaw4, &AimPitch4);
        break;
    case 1:
        TrackDirection(0.7f, &AimYaw, &AimPitch, TrackRate);
        DecayToZero(&LeanPitch, this);
        DecayToZero(&LeanRoll, this);
        DecayPairToZero(this, &AimYaw2, &AimPitch2);
        DecayPairToZero(this, &AimYaw3, &AimPitch3);
        DecayPairToZero(this, &AimYaw4, &AimPitch4);
        break;
    case 2:
        DecayPairToZero(this, &AimYaw, &AimPitch);
        TrackPitch(0.9f, &LeanPitch, TrackRate);
        DecayToZero(&LeanRoll, this);
        DecayPairToZero(this, &AimYaw2, &AimPitch2);
        DecayPairToZero(this, &AimYaw3, &AimPitch3);
        DecayPairToZero(this, &AimYaw4, &AimPitch4);
        break;
    case 3: {
        DecayPairToZero(this, &AimYaw, &AimPitch);
        DecayToZero(&LeanPitch, this);
        FVector Heading;
        Heading = AimViewDir;
        Heading.Z = 0.f;
        Heading = Heading.SafeNormal();
        FVector Base;
        Base = AimOriginalDir;
        Base.Z = 0.f;
        Base = Base.SafeNormal();
        if (Abs(Heading | Base) < MAX_SIDE_COSINE) {
            FLOAT MaxStep = TrackRate * AimDeltaTime;
            FLOAT Target = (Heading ^ AimOriginalDir).Z > 0.f ? AimMinVertAngle : AimMaxVertAngle;
            LeanRoll = Clamp(Clamp(Target - LeanRoll, -MaxStep, MaxStep) + LeanRoll, AimMinVertAngle,
                             AimMaxVertAngle);
        }
        DecayPairToZero(this, &AimYaw2, &AimPitch2);
        DecayPairToZero(this, &AimYaw3, &AimPitch3);
        DecayPairToZero(this, &AimYaw4, &AimPitch4);
        break;
    }
    case 4:
        DecayPairToZero(this, &AimYaw, &AimPitch);
        DecayToZero(&LeanPitch, this);
        DecayToZero(&LeanRoll, this);
        TrackDirection(0.85f, &AimYaw2, &AimPitch2, TrackRate);
        DecayPairToZero(this, &AimYaw3, &AimPitch3);
        DecayPairToZero(this, &AimYaw4, &AimPitch4);
        break;
    case 5:
        DecayPairToZero(this, &AimYaw, &AimPitch);
        DecayToZero(&LeanPitch, this);
        DecayToZero(&LeanRoll, this);
        DecayPairToZero(this, &AimYaw2, &AimPitch2);
        TrackDirection(0.85f, &AimYaw3, &AimPitch3, TrackRate);
        DecayPairToZero(this, &AimYaw4, &AimPitch4);
        break;
    case 6:
        DecayPairToZero(this, &AimYaw, &AimPitch);
        DecayToZero(&LeanPitch, this);
        DecayToZero(&LeanRoll, this);
        DecayPairToZero(this, &AimYaw2, &AimPitch2);
        DecayPairToZero(this, &AimYaw3, &AimPitch3);
        TrackDirection(0.85f, &AimYaw4, &AimPitch4, TrackRate);
        break;
    }
    AimMode = 0;
}

// Aims at ViewDir, measured from OriginalDir. The limits are in degrees.
void USkeletalMeshInstance::SetAimMode(INT Mode, const FVector &ViewDir,
                                       const FVector &OriginalDir, FLOAT MinHori, FLOAT MaxHori,
                                       FLOAT MinVert, FLOAT MaxVert)
{
    AimMode = Mode;
    AimViewDir = ViewDir;
    AimOriginalDir = OriginalDir;
    AimMinHoriAngle = DEG_TO_RAD * MinHori;
    AimMaxHoriAngle = DEG_TO_RAD * MaxHori;
    AimMinVertAngle = DEG_TO_RAD * MinVert;
    AimMaxVertAngle = DEG_TO_RAD * MaxVert;
}

void USkeletalMeshInstance::RotateAboutFirstAxis(INT Bone, FLOAT Angle)
{
    FCoords Coords = CachedCoords(Bone).Transpose();
    Coords.RotateAboutAxis(unk_338, Angle);
    Coords = Coords.Transpose();
    CachedCoords(Bone).XAxis = Coords.XAxis;
    CachedCoords(Bone).YAxis = Coords.YAxis;
    CachedCoords(Bone).ZAxis = Coords.ZAxis;
}

void USkeletalMeshInstance::RotateAboutUnitZ(INT Bone, FLOAT Angle)
{
    FCoords Coords = CachedCoords(Bone).Transpose();
    Coords.RotateAboutAxis(GMath_UnitZ, Angle);
    Coords = Coords.Transpose();
    CachedCoords(Bone).XAxis = Coords.XAxis;
    CachedCoords(Bone).YAxis = Coords.YAxis;
    CachedCoords(Bone).ZAxis = Coords.ZAxis;
}

void USkeletalMeshInstance::RotateAboutAxisAndZ(INT Bone, FLOAT Pitch, FLOAT Yaw)
{
    FCoords Coords = CachedCoords(Bone).Transpose();
    Coords.RotateAboutAxis(unk_338, Pitch);
    Coords.RotateAboutAxis(GMath_UnitZ, Yaw);
    Coords = Coords.Transpose();
    CachedCoords(Bone).XAxis = Coords.XAxis;
    CachedCoords(Bone).YAxis = Coords.YAxis;
    CachedCoords(Bone).ZAxis = Coords.ZAxis;
}

void USkeletalMeshInstance::RotateAboutSecondAxis(INT Bone, FLOAT Angle)
{
    FCoords Coords = CachedCoords(Bone).Transpose();
    Coords.RotateAboutAxis(unk_344, Angle);
    Coords = Coords.Transpose();
    CachedCoords(Bone).XAxis = Coords.XAxis;
    CachedCoords(Bone).YAxis = Coords.YAxis;
    CachedCoords(Bone).ZAxis = Coords.ZAxis;
}

void USkeletalMeshInstance::ApplyBoneRotations(INT Bone)
{
    GetMesh();
    switch (Bone) {
    case 4:
        if (AimYaw4 != 0.f || AimPitch4 != 0.f)
            RotateAboutAxisAndZ(Bone, AimPitch4, AimYaw4);
        // fall through
    case 5:
        if (LeanPitch != 0.f)
            RotateAboutFirstAxis(Bone, LeanPitch * 0.5f);
        break;
    case 6:
        if (AimYaw != 0.f || AimPitch != 0.f)
            RotateAboutAxisAndZ(Bone, AimPitch, AimYaw);
        else if (LeanRoll != 0.f)
            RotateAboutSecondAxis(Bone, LeanRoll);
        else if (AimYaw2 != 0.f || AimPitch2 != 0.f)
            RotateAboutAxisAndZ(Bone, AimPitch2 * 0.5f, AimYaw2 * 0.5f);
        else if (AimYaw3 != 0.f || AimPitch3 != 0.f)
            RotateAboutAxisAndZ(Bone, AimPitch3 * 0.5f, AimYaw3 * 0.5f);
        break;
    case 21:
        if (AimYaw2 != 0.f || AimPitch2 != 0.f)
            RotateAboutAxisAndZ(Bone, AimPitch2, AimYaw2);
        break;
    case 23:
        if (AimYaw3 != 0.f || AimPitch3 != 0.f)
            RotateAboutAxisAndZ(Bone, AimPitch3, AimYaw3 * 0.33333f);
        break;
    case 24:
        if (AimYaw3 != 0.f)
            RotateAboutUnitZ(Bone, AimYaw3 * 0.66666f);
        break;
    }
}

// Scaffolding for the link, not part of the units.
void Driver_SkeletalAiming(USkeletalMeshInstance **Instances, INT Mode, FVector *Vectors,
                           FLOAT MinHori, FLOAT MaxHori, FLOAT MinVert, FLOAT MaxVert)
{
    Instances[0]->UpdateAimAngles();
    Instances[1]->UpdateAimAngles();
    Instances[0]->SetAimMode(Mode, Vectors[0], Vectors[1], MinHori, MaxHori, MinVert, MaxVert);
    Instances[0]->ApplyBoneRotations(Mode);
}
