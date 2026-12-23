// versus_emitter_tick.cpp -- advancing an emitter actor and the particle emitters it holds
#include "versus_build.h"
#include "versus_unreal_object.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT Value) { return ((FLOAT)sqrt(Value)); }
inline FLOAT Abs(FLOAT Value) { return Value >= 0.0f ? Value : -Value; }
inline FLOAT Max(FLOAT A, FLOAT B) { return A >= B ? A : B; }

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
};

template<class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

// A random range. This build stores the upper bound first.
struct FRange {
    FLOAT Max;
    FLOAT Min;

    FLOAT GetCenter() const { return (Min + Max) * 0.5f; }
    FLOAT GetRand() const;                                        // RVA 0xaf020
};

struct FRangeVector {
    FRange X;
    FRange Y;
    FRange Z;

    FVector GetRand() const;                                      // RVA 0xaf050
};

// A box whose corners span exactly one unit along X is empty.
struct UnnamedBox_86830 {
    FVector Min;
    FVector Max;

    UBOOL IsEmpty() const { return Min.X - Max.X == 1.0f; }
    void Init();                                            // RVA 0x81b40
    UnnamedBox_86830 &operator+=(const UnnamedBox_86830 &Other);        // RVA 0x86830
};
typedef UnnamedBox_86830 FBox;

enum ELevelTick {
    LEVELTICK_TimeOnly = 0,
    LEVELTICK_ViewportsOnly = 1,
    LEVELTICK_All = 2
};

// The hash that finds actors by place.
class FCollisionOctreeA {
public:
    void AddActor(class AActor *Actor);                     // RVA 0x1198a0
    // FAKEMATCH: an ordinary member. __stdcall imitates the convention the link gives it.
    void __stdcall RemoveActor(class AActor *Actor);        // RVA 0x119a20
};

class ULevel : public UObject {
public:
    // FAKEMATCH: an ordinary member. __stdcall imitates the convention the link gives it, with
    // every argument on the stack.
    UBOOL __stdcall DestroyActor(class AActor *Actor, UBOOL bNetForce);  // RVA 0x11a790

    BYTE unk_28[0x3a48 - 0x28];
    FCollisionOctreeA *Hash;
};

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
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
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    void SetCollision(UBOOL NewCollideActors, UBOOL NewBlockActors, UBOOL NewBlockPlayers);
    void SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight);

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0x1a4 - 0x8c];
    ULevel *XLevel;
    BYTE unk_1a8[0x1dc - 0x1a8];
    TArray<AActor *> Touching;
    BYTE unk_1e8[0x268 - 0x1e8];
    FLOAT CollisionRadius;
    FLOAT CollisionHeight;
    BYTE unk_270[0x2e6 - 0x270];
    BYTE unk_2e6;
    BYTE unk_2e7;
    DWORD unk_2e8_0 : 15;
    DWORD bDeleteMe : 1;
    DWORD unk_2ec_0 : 2;
    DWORD bNetDirty : 1;
    DWORD unk_2ec_3 : 29;
    DWORD unk_2f0_0 : 12;
    DWORD bCollideActors : 1;
    DWORD unk_2f4;
};

// FAKEMATCH: the original is a member of AActor itself, which drops what is cached for drawing the
// actor. The class only gives the call the symbol of the recorded body in versus_vd3_item_0329.cpp.
class UnnamedOwner_90c90 {
public:
    void Invalidate();                                      // RVA 0x90de0
};

class UParticleEmitter : public UObject {
public:
    virtual void Initialize(INT InMaxParticles);            // slot 22
    virtual void FreeParticles();
    virtual void Reset();                                   // slot 24
    virtual void VirtualSlot25();
    virtual void HandleActorForce(AActor *Other, FLOAT DeltaTime);      // slot 26
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void UpdateParticles(FLOAT DeltaTime);          // slot 29

    BYTE unk_28[0x9c - 0x28];
    FVector GlobalOffset;
    BYTE unk_a8[0xc0 - 0xa8];
    FBox BoundingBox;
    BYTE unk_d8[0x150 - 0xd8];
    INT MaxParticles;
    FRange AutoResetTimeRange;
    BYTE unk_15c[0x1e0 - 0x15c];
    DWORD unk_1e0_0 : 6;
    DWORD UseActorForces : 1;
    DWORD unk_1e0_7 : 2;
    DWORD AutoDestroy : 1;
    DWORD AutoReset : 1;
    DWORD Disabled : 1;
    DWORD unk_1e0_12 : 6;
    DWORD AcceptsProjectors : 1;
    DWORD unk_1e0_19 : 13;
    DWORD unk_1e4_0 : 2;
    DWORD Initialized : 1;
    DWORD Inactive : 1;
    DWORD AllParticlesDead : 1;
    DWORD WarmedUp : 1;
    BYTE unk_1e8[0x300 - 0x1e8];
    FLOAT SecondsBeforeInactive;
    BYTE unk_304[0x310 - 0x304];
    FRange LifetimeRange;
    BYTE unk_318[0x394 - 0x318];
    FLOAT WarmupTicksPerSecond;
    FLOAT RelativeWarmupTime;
    class AEmitter *Owner;
    FLOAT InactiveTime;
    BYTE unk_3a4[0x3bc - 0x3a4];
    FLOAT InitialDelay;
    FLOAT TimeTillReset;
};

class AEmitter : public AActor {
public:
    virtual void Initialize();                              // slot 78
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    TArray<UParticleEmitter *> Emitters;
    DWORD AutoDestroy : 1;
    DWORD AutoReset : 1;
    FRangeVector GlobalOffsetRange;
    FRange TimeTillResetRange;
    INT Initialized;
    FBox BoundingBox;
    FVector GlobalOffset;
    FLOAT EmitterRadius;
    FLOAT EmitterHeight;
    FLOAT TimeTillReset;
    class UParticleMaterial *ParticleMaterial;
    DWORD ActorForcesEnabled : 1;
    DWORD UseParticleProjectors : 1;
    DWORD DeleteParticleEmitters : 1;
    DWORD bNetworkTrigger : 1;
};

// AEmitter::Tick
UBOOL AEmitter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (!Initialized)
        Initialize();
    if (!bDeleteMe && TickType != LEVELTICK_ViewportsOnly) {
        BoundingBox.Init();
        UBOOL ActorForces = 0;
        UBOOL AllDead = 1;
        UBOOL AllDisabled = 1;
        UseParticleProjectors = 0;
        for (INT i = 0; i < Emitters.Num(); i++) {
            UParticleEmitter *Emitter = Emitters(i);
            if (!Emitter || Emitter->Disabled)
                continue;
            UseParticleProjectors |= Emitter->AcceptsProjectors;
            AllDisabled = 0;
            if (!Emitter->Initialized)
                Emitter->Initialize(Emitter->MaxParticles);
            Emitter->Owner = this;

            if (Emitter->InitialDelay != 0.0f) {
                Emitter->InitialDelay -= DeltaTime;
                if (Emitter->InitialDelay > 0.0f) {
                    AllDead = 0;
                    continue;
                }
                Emitter->InitialDelay = 0.0f;
            }
            Emitter->GlobalOffset = GlobalOffset;

            if (!Emitter->WarmedUp && Emitter->WarmupTicksPerSecond != 0.0f
                && Emitter->RelativeWarmupTime != 0.0f) {
                FLOAT WarmupTime = Emitter->LifetimeRange.GetCenter() * Emitter->RelativeWarmupTime;
                FLOAT WarmupDelta = 1.0f / Emitter->WarmupTicksPerSecond;
                for (INT Step = 0; Step < (INT)(WarmupTime * Emitter->WarmupTicksPerSecond); Step++)
                    Emitter->UpdateParticles(WarmupDelta);
                Emitter->WarmedUp = 1;
            }

            if (!Emitter->AllParticlesDead) {
                if (Emitter->Inactive)
                    Emitter->InactiveTime += DeltaTime;
                else
                    Emitter->InactiveTime = 0.0f;
                if (AutoDestroy || bNetworkTrigger || Emitter->SecondsBeforeInactive == 0.0f
                    || !(Emitter->InactiveTime > Emitter->SecondsBeforeInactive))
                    Emitter->UpdateParticles(DeltaTime);
                Emitter->Inactive = 1;
                AllDead = 0;
                ActorForces |= Emitter->UseActorForces;
                if (Emitter->UseActorForces) {
                    for (INT j = 0; j < Touching.Num(); j++) {
                        AActor *Other = Touching(j);
                        if (Other && Other->unk_2e6 && !Other->bDeleteMe)
                            Emitter->HandleActorForce(Other, DeltaTime);
                    }
                }
            } else if (Emitters(i)->AutoReset && !AutoReset) {
                if (Emitters(i)->TimeTillReset - DeltaTime > 0.0f) {
                    Emitters(i)->TimeTillReset -= DeltaTime;
                } else {
                    Emitters(i)->TimeTillReset = Emitters(i)->AutoResetTimeRange.GetRand();
                    Emitters(i)->Reset();
                }
            } else if (Emitters(i)->AutoDestroy && !AutoDestroy) {
                Emitters(i)->Disabled = 1;
            }

            if (!Emitter->BoundingBox.IsEmpty())
                BoundingBox += Emitter->BoundingBox;
        }

        if (ActorForces) {
            if (!ActorForcesEnabled)
                SetCollision(1, 0, 0);
            FVector Low = BoundingBox.Min - Location;
            FVector High = BoundingBox.Max - Location;
            FLOAT ExtentX = Max(Abs(Low.X), Abs(High.X));
            FLOAT ExtentY = Max(Abs(Low.Y), Abs(High.Y));
            FLOAT Height = Max(Abs(Low.Z), Abs(High.Z));
            FLOAT Radius = appSqrt(ExtentX * ExtentX + ExtentY * ExtentY);
            if (Radius > EmitterRadius || Height > EmitterHeight) {
                if (Radius > EmitterRadius)
                    EmitterRadius = Radius * 1.2;
                if (Height > EmitterHeight)
                    EmitterHeight = Height * 1.2;
                SetCollisionSize(EmitterRadius, EmitterHeight);
            }
            ActorForcesEnabled = 1;
        } else if (ActorForcesEnabled) {
            SetCollision(0, 0, 0);
            ActorForcesEnabled = 0;
        }

        if (AllDead) {
            if (!AllDisabled && Emitters.Num() && AutoDestroy) {
                XLevel->DestroyActor(this, 0);
                return 1;
            }
            if (AutoReset && !AutoDestroy) {
                if (TimeTillReset - DeltaTime > 0.0f) {
                    TimeTillReset -= DeltaTime;
                } else {
                    GlobalOffset = GlobalOffsetRange.GetRand();
                    TimeTillReset = TimeTillResetRange.GetRand();
                    for (INT i = 0; i < Emitters.Num(); i++)
                        Emitters(i)->Reset();
                }
            }
        }
        ((UnnamedOwner_90c90 *)this)->Invalidate();
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
extern const FVector *GMath_UnitX;
extern const FVector *GMath_Zero;
__declspec(noinline) void UnnamedBox_86830::Init()
{
    Min = *GMath_UnitX;
    Max = *GMath_Zero;
}
__declspec(noinline) void AActor::SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight)
{
    if (bCollideActors && XLevel && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    CollisionRadius = NewRadius;
    CollisionHeight = NewHeight;
    if (bCollideActors && XLevel && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}
void Driver_Init(FBox *Box, FBox *Other)
{
    Escape(&GMath_UnitX);
    Escape(&GMath_Zero);
    Box->Init();
    Escape(Box);
    Other->Init();
}
UBOOL Driver_Tick(AEmitter *Emitter) { return Emitter->Tick(0.0f, LEVELTICK_All); }
