// Skeletal mesh instance: the aim angles of the bones, eased every tick toward a direction or back to rest.
// Four angle pairs and two single angles sit at 0x2e0-0x304; the mode at 0x30c picks the one that tracks.
// Function and field names are invented: the script classes do not name them.
typedef float FLOAT;
typedef int INT;
typedef unsigned char BYTE;

extern "C" double __cdecl asin(double);
extern "C" double __cdecl acos(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(asin, acos, sqrt)

inline FLOAT appAsin(FLOAT A) { return (FLOAT)asin(A); }
inline FLOAT appAcos(FLOAT A) { return (FLOAT)acos(A); }
inline FLOAT appSqrt(FLOAT A) { return (FLOAT)sqrt(A); }
inline FLOAT Abs(FLOAT A) { return (A >= 0.f) ? A : -A; }
inline FLOAT ClampInline(FLOAT X, FLOAT Min, FLOAT Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}
FLOAT Clamp(FLOAT X, FLOAT Min, FLOAT Max);     // 0x4f040, called out of line

struct FVector {
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector SafeNormal() const;
};

inline FVector operator^(const FVector &A, const FVector &B)
{
    return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
}

class USkeletalMeshInstance {
public:
    BYTE unk_0[0x2e0];
    FLOAT AimYaw, AimPitch;             // 0x2e0
    FLOAT LeanPitch;                    // 0x2e8
    FLOAT LeanRoll;                     // 0x2ec
    FLOAT AimYaw2, AimPitch2;           // 0x2f0
    FLOAT AimYaw3, AimPitch3;           // 0x2f8
    FLOAT AimYaw4, AimPitch4;           // 0x300
    FLOAT AimDeltaTime;                 // 0x308
    INT AimMode;                        // 0x30c
    FLOAT MinYaw, MaxYaw;               // 0x310
    FLOAT MinPitch, MaxPitch;           // 0x318
    FVector AimDirection;               // 0x320
    FVector BaseDirection;              // 0x32c
    BYTE unk_338[0x350 - 0x338];
    FLOAT TrackRate;                    // 0x350
    FLOAT RestRate;                     // 0x354

    void __stdcall UpdateAimAngles();
    void TrackPitch(FLOAT Scale, FLOAT *Pitch, FLOAT MaxRate);
    void TrackDirection(FLOAT Scale, FLOAT *Yaw, FLOAT *Pitch, FLOAT MaxRate);
};

// 0xbdd60: moves an angle toward zero at the rest rate.
void DecayToZero(FLOAT *Value, USkeletalMeshInstance *Owner)
{
    if (*Value > 0.f) {
        FLOAT V = *Value - Owner->RestRate * Owner->AimDeltaTime;
        *Value = 0.f >= V ? 0.f : V;
    } else if (*Value < 0.f) {
        FLOAT V = Owner->RestRate * Owner->AimDeltaTime + *Value;
        *Value = 0.f <= V ? 0.f : V;
    }
}

__forceinline void DecayToZeroRate(FLOAT *Value, FLOAT Rate, USkeletalMeshInstance *Owner)
{
    if (*Value > 0.f) {
        FLOAT V = *Value - Rate * Owner->AimDeltaTime;
        *Value = 0.f >= V ? 0.f : V;
    } else if (*Value < 0.f) {
        FLOAT V = Rate * Owner->AimDeltaTime + *Value;
        *Value = 0.f <= V ? 0.f : V;
    }
}

// 0xbddd0: moves two angles toward zero so that both arrive together.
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

// 0xbdf40: moves a pitch toward the pitch of the aim direction.
void USkeletalMeshInstance::TrackPitch(FLOAT Scale, FLOAT *Pitch, FLOAT MaxRate)
{
    FLOAT Delta = appAsin(ClampInline(AimDirection.Z, -1.f, 1.f)) * Scale - *Pitch;
    FLOAT MaxStep = MaxRate * AimDeltaTime;
    Delta = ClampInline(Delta, -MaxStep, MaxStep);
    FLOAT High = Scale * MaxPitch;
    FLOAT Low = Scale * MinPitch;
    *Pitch = ClampInline(Delta + *Pitch, Low, High);
}

// 0xbe020: turns a yaw and pitch pair toward the aim direction, relative to the base direction.
void USkeletalMeshInstance::TrackDirection(FLOAT Scale, FLOAT *Yaw, FLOAT *Pitch, FLOAT MaxRate)
{
    FLOAT RateYaw = MaxRate;
    FLOAT RatePitch = MaxRate;
    FLOAT TargetPitch = appAsin(ClampInline(AimDirection.Z, -1.f, 1.f));
    TargetPitch *= Scale;
    FLOAT DeltaPitch = TargetPitch - *Pitch;
    FVector Base = BaseDirection;
    Base.Z = 0.f;
    Base = Base.SafeNormal();
    FVector Heading = AimDirection;
    Heading.Z = 0.f;
    Heading = Heading.SafeNormal();

    FLOAT CosAngle = ClampInline(Base | Heading, -1.f, 1.f);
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
    DeltaYaw = ClampInline(DeltaYaw, -YawStep, YawStep);
    FLOAT High = Scale * MaxYaw;
    FLOAT Low = Scale * MinYaw;
    *Yaw = ClampInline(DeltaYaw + *Yaw, Low, High);

    FLOAT PitchStep = RatePitch * AimDeltaTime;
    DeltaPitch = ClampInline(DeltaPitch, -PitchStep, PitchStep);
    FLOAT PitchHigh = Scale * MaxPitch;
    FLOAT PitchLow = Scale * MinPitch;
    *Pitch = ClampInline(DeltaPitch + *Pitch, PitchLow, PitchHigh);
}

// 0xbe8a0: tracks the angles of the current mode and lets the others return to rest.
void __stdcall USkeletalMeshInstance::UpdateAimAngles()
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
        FVector Heading = AimDirection;
        Heading.Z = 0.f;
        Heading = Heading.SafeNormal();
        FVector Base = BaseDirection;
        Base.Z = 0.f;
        Base = Base.SafeNormal();
        if (Abs(Heading | Base) < 0.707f) {
            FLOAT MaxStep = TrackRate * AimDeltaTime;
            FLOAT Target = (Heading ^ BaseDirection).Z > 0.f ? MinPitch : MaxPitch;
            LeanRoll = Clamp(Clamp(Target - LeanRoll, -MaxStep, MaxStep) + LeanRoll,
                             MinPitch, MaxPitch);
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

// Scaffolding for the link, not part of the unit.
extern void (__stdcall USkeletalMeshInstance::*GUpdateTaken)();
void Driver_UpdateAimAngles(USkeletalMeshInstance *Instance)
{
    GUpdateTaken = &USkeletalMeshInstance::UpdateAimAngles;
    Instance->UpdateAimAngles();
}
