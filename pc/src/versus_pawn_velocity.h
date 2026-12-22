// versus_pawn_velocity.h -- pawn members of the velocity step and its script event (Versus)
#ifndef VERSUS_PAWN_VELOCITY_H
#define VERSUS_PAWN_VELOCITY_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned __int64 QWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    friend FVector operator*(FLOAT Scale, const FVector &V)
    {
        return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
    }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator/(FLOAT Scale) const
    {
        return *this * (1.f / Scale);
    }
    FVector &operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FLOAT Size() const { return (FLOAT)sqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return *this | *this; }
    UBOOL operator==(const FVector &V) const { return X == V.X && Y == V.Y && Z == V.Z; }
    FVector SafeNormal() const;
};

extern const FVector *GMath_Zero;

enum EName { NAME_PROBEMIN = 0x12c, NAME_ModifyVelocity = 0x152, NAME_PROBEMAX = 0x16c };

struct FName {
    INT Index;

    FName(EName N) : Index(N) {}
};

#pragma pack(push, 4)
struct FStateFrame {
    BYTE unk_0[0x1c];
    QWORD ProbeMask;                        // +0x1c
};
#pragma pack(pop)

class UFunction;

class UObject {
public:
    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);

    BYTE         unk_4[0xc - 0x4];
    FStateFrame *StateFrame;                // +0x0c, set while the object runs state code
    BYTE         unk_10[0x28 - 0x10];

    UFunction *FindFunctionChecked(FName InName, UBOOL Global = 0);
    UBOOL IsProbing(FName ProbeName) const
    {
        return ProbeName.Index < NAME_PROBEMIN || ProbeName.Index >= NAME_PROBEMAX || !StateFrame
            || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_PROBEMIN)));
    }
};

class AActor : public UObject {
public:
    BYTE     unk_28[0x8c - 0x28];
    FVector  Velocity;                      // +0x8c
    FVector  Acceleration;                  // +0x98
    BYTE     unk_a4[0x2f4 - 0xa4];
    DWORD    unk_2f4_0 : 16;                // +0x2f4
    DWORD    bIsAPlayerController : 1;

    void eventModifyVelocity(FLOAT DeltaTime, FVector OldVelocity);
};

class APawn : public AActor {
public:
    BYTE     unk_2f8[0x38c - 0x2f8];
    AActor  *Controller;                    // +0x38c
    BYTE     unk_390[0x39c - 0x390];
    FLOAT    DesiredSpeed;                  // +0x39c
    BYTE     unk_3a0[0x3d8 - 0x3a0];
    FLOAT    AccelRate;                     // +0x3d8
    BYTE     unk_3dc[0x3e4 - 0x3dc];
    FLOAT    WalkingPct;                    // +0x3e4
    BYTE     unk_3e8[0x4a8 - 0x3e8];
    DWORD    unk_4a8_0 : 2;                 // +0x4a8
    DWORD    bIsWalking : 1;
    DWORD    unk_4a8_3 : 2;
    DWORD    bIsCrouched : 1;

    void calcVelocity(FVector AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed, FLOAT Friction,
                      INT bFluid, INT bBrake);
};

#endif
