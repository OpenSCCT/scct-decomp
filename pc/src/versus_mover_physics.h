// versus_mover_physics.h -- what AMover::physMover reads (Versus)
//
// Member names and offsets come from the script class index.
#ifndef VERSUS_MOVER_PHYSICS_H
#define VERSUS_MOVER_PHYSICS_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }

template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator/(FLOAT Scale) const
    {
        FLOAT RScale = 1.f / Scale;
        return FVector(X * RScale, Y * RScale, Z * RScale);
    }
};

extern const FVector &GMath_Zero;

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    FRotator operator+(const FRotator &R) const
    {
        return FRotator(Pitch + R.Pitch, Yaw + R.Yaw, Roll + R.Roll);
    }
    FRotator operator-(const FRotator &R) const
    {
        return FRotator(Pitch - R.Pitch, Yaw - R.Yaw, Roll - R.Roll);
    }
    FRotator operator*(FLOAT Scale) const
    {
        return FRotator(appTrunc(Pitch * Scale), appTrunc(Yaw * Scale), appTrunc(Roll * Scale));
    }
};

enum EName { NAME_KeyFrameReached = 0x11b8 };

struct FName {
    INT Index;

    FName(EName N) : Index(N) {}
};

class AActor;
class UFunction;
class ULevel;
class UMaterial;
class UPrimitive;

struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0)
        : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
          Time(InTime), Item(-1), Material(0), bNonBlocking(0)
    {
    }
};

class UObject {
public:
    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);

    BYTE unk_4[0x28 - 0x4];

    UFunction *FindFunctionChecked(FName InName, UBOOL Global = 0);
};

class ALevelInfo;

class AActor : public UObject {
public:
    BYTE        unk_28[0x80 - 0x28];
    FVector     Location;                   // +0x80
    FVector     Velocity;                   // +0x8c
    BYTE        unk_98[0x1a0 - 0x98];
    ALevelInfo *Level;                      // +0x1a0
    ULevel     *XLevel;                     // +0x1a4
    BYTE        unk_1a8[0x2f0 - 0x1a8];
    DWORD       unk_2f0_0 : 29;             // +0x2f0
    DWORD       bInterpolating : 1;
    BYTE        unk_2f4[0x2f8 - 0x2f4];

    ULevel *GetLevel() const { return XLevel; }
};

class ALevelInfo : public AActor {
public:
    BYTE     unk_2f8[0x3b0 - 0x2f8];
    FLOAT    TimeSeconds;                   // +0x3b0
};

enum EMoverGlideType { MV_GlideByTime = 1 };

class AMover : public AActor {
public:
    BYTE     unk_2f8[0x31c - 0x2f8];
    FVector  KeyPos[8];                     // +0x31c
    FVector  BasePos;                       // +0x37c
    FVector  OldPos;                        // +0x388
    BYTE     unk_394[0x3ac - 0x394];
    FRotator KeyRot[8];                     // +0x3ac
    FRotator BaseRot;                       // +0x40c
    FRotator OldRot;                        // +0x418
    BYTE     unk_424[0x430 - 0x424];
    FLOAT    fLastTimeMoverMoves;           // +0x430
    BYTE     unk_434[0x498 - 0x434];
    FLOAT    PhysAlpha;                     // +0x498
    FLOAT    PhysRate;                      // +0x49c
    BYTE     unk_4a0[0x4dd - 0x4a0];
    BYTE     MoverGlideType;                // +0x4dd
    BYTE     unk_4de;
    BYTE     KeyNum;                        // +0x4df

    void physMover(FLOAT DeltaTime);
    void eventKeyFrameReached()
    {
        ProcessEvent(FindFunctionChecked(NAME_KeyFrameReached), 0);
    }
};

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
};

#endif
