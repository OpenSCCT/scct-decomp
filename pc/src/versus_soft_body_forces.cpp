// versus_soft_body_forces.cpp -- pushing the particles of a soft body from world space
#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_canvas_matrix.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appFrand() { return rand() / (FLOAT)32768; }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

inline FPlane::FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW)
{
    X = InX;
    Y = InY;
    Z = InZ;
    W = InW;
}

template<class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

inline FLOAT SizeSquared(const FVector &V) { return V.X * V.X + V.Y * V.Y + V.Z * V.Z; }

class AActor : public UObject {
public:
    FMatrix WorldToLocal() const;                           // RVA 0x9e3b0

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;
    FVector PrePivot;
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;
    BYTE unk_ec[0x23c - 0xec];
    FLOAT DrawScale;
};

// One mass point of the body.
struct FESBParticle {
    DWORD Flags;
    FVector Location;
    BYTE unk_10[0x48 - 0x10];
};

// An actor hung on the body.
struct FESBKeyedEntry {
    AActor *Actor;
    INT Hook;
    INT TargetX;
    INT TargetZ;
};

class UESoftBody : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void AddImpulse(INT Index, const FVector &Impulse);
    virtual void MoveAttached(AActor *Actor, const FVector &Move);
    virtual void VirtualSlot50();
    virtual void ExplosionHit(const FVector &Center, const FVector &Momentum);

    BYTE unk_28[0x54 - 0x28];
    AActor *Owner;
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;
    BYTE unk_7c[0x88 - 0x7c];
    TArray<FESBKeyedEntry> Attachments;
    BYTE unk_94[0x134 - 0x94];
    FLOAT HitDamping;
};

// UESoftBody::MoveAttached
void UESoftBody::MoveAttached(AActor *Actor, const FVector &Move)
{
    FMatrix WorldToLocal = Owner->WorldToLocal();
    for (INT i = 0; i < Attachments.Num(); i++) {
        if (Actor && Attachments(i).Actor == Actor) {
            AddImpulse(Attachments(i).Hook, WorldToLocal.TransformNormal(Move * HitDamping));
            return;
        }
    }
}

// UESoftBody::ExplosionHit
void UESoftBody::ExplosionHit(const FVector &Center, const FVector &Momentum)
{
    FVector LocalCenter = Owner->WorldToLocal().TransformFVector(Center);
    FVector Delta;
    for (INT i = 0; i < Particles.Num(); i++) {
        Delta = Particles(i).Location - LocalCenter;
        FLOAT Strength = appFrand();
        FLOAT SquareSum = SizeSquared(Delta);
        if (SquareSum >= 1.e-8f) {
            FLOAT InvSize = 1.f / appSqrt(SquareSum);
            FLOAT Scale = InvSize * (Strength + 1.f) * 500.f;
            Delta *= Scale;
        }
        AddImpulse(i, Delta);
    }
}
