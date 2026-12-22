// versus_sbase_mine_prox_explosion.cpp -- the explosion of a proximity mine

// ULevel::SpawnActor was compiled with FName declared a structure.
struct FName;

#include "versus_sbase_mission_types.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, fabs)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

inline INT Square(INT A) { return A * A; }

enum { TRACE_MineBlocks = 0x286 };      // name invented
enum { SPAWNOFFENSE, SPAWNDEFENSE };

// SBase.SExtincteur
class ASExtincteur : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SProjFrag; only what the explosion reads is named.
class ASProjFrag : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE     unk_2f8[0x368 - 0x2f8];
    BITFIELD bExploding : 1;
};

struct ASPlayerController_eventClientShake_Parms {
    INT   Strength;
    INT   Speed;
    INT   FadeOut;
    UBOOL bTilt;
    UBOOL bShake;
    UBOOL bRumble;
};

inline void eventClientShake(ASPlayerController *Controller, INT Strength, INT Speed, INT FadeOut,
                             UBOOL bTilt, UBOOL bShake, UBOOL bRumble)
{
    ASPlayerController_eventClientShake_Parms Parms;
    Parms.Strength = Strength;
    Parms.Speed = Speed;
    Parms.FadeOut = FadeOut;
    Parms.bTilt = bTilt;
    Parms.bShake = bShake;
    Parms.bRumble = bRumble;
    Controller->ProcessEvent(Controller->FindFunctionChecked(NAME_ClientShake, 0), &Parms, 0);
}

struct AActor_eventNotifyNoise_Parms {
    FLOAT Loudness;
};

// The parameters of the controllers' PawnTakeDamage, which begin as TakeDamage's do.
struct APlayerController_eventPawnTakeDamage_Parms {
    INT     Damage;
    APawn  *InstigatedBy;
    FVector HitLocation;
    FVector Momentum;
    DWORD   DamageType;
    INT     PillTag;
    INT     PercentDamageRefillable;
};

// FAKEMATCH: Cast itself, which retail keeps as a call at two of the four places below that use it
template<class T> __declspec(noinline) T *CastCall(UObject *Object)
{
    return Cast<T>(Object);
}

// ASMineProx::Explosion: hurts the pawns and objects within range that nothing shields, and shakes
// the view of the pawns that are farther away.
void ASMineProx::Explosion()
{
    GetLevel()->SpawnActor(ExplosionEffect, NAME_None, Location, Rotation, 0, 0, 0, this, 0);
    Exploded = 1;

    AActor_eventNotifyNoise_Parms Noise;
    Noise.Loudness = 1.0f;
    CallScriptFunc(this, NAME_NotifyNoise, &Noise);
    for (AController *C = Level->ControllerList; C; C = C->nextController)
        if (C->bIsPlayer)
            C->CheckHearSound(this, 1, ExplodeSound, FVector(1.5f, 1000.0f, 1.0f), 1000.0f, 1, 0);

    if (!PcOwner && Owner && ((APawn *)Owner)->Controller)
        PcOwner = (ASPlayerController *)((APawn *)Owner)->Controller;
    APlayerController_eventPawnTakeDamage_Parms Parms;
    Parms.InstigatedBy = PcOwner ? PcOwner->Pawn : 0;
    Parms.PercentDamageRefillable = PercentDamageRefillable;
    Parms.PillTag = 0;
    bExploding = 1;

    for (INT i = 0; i < GetLevel()->Actors.Num(); i++) {
        AActor *Actor = GetLevel()->Actors(i);
        if (!Actor || Actor == this)
            continue;
        const FVector &ActorLocation = Actor->Location;
        INT DistSquared = (ActorLocation - refloc).SizeSquared();
        if (DistSquared < Square(MyRange)) {
            FCheckResult Hit;
            if (IsKindOf(Actor, ASBasePawn::StaticClass())) {
                ASBasePawn *Pawn = (ASBasePawn *)Actor;
                GetLevel()->SingleLineCheck(Hit, this, ActorLocation, refloc, TRACE_MineBlocks,
                                            GMath_Zero);
                if (Hit.Time != 1.0f) {
                    FLOAT Height = Actor->CollisionHeight * 0.9f;
                    FVector End = Actor->Location;
                    End.Z += Height;
                    GetLevel()->SingleLineCheck(Hit, this, End, refloc, TRACE_MineBlocks,
                                                GMath_Zero);
                    if (Hit.Time != 1.0f) {
                        End.Z -= Height * 2;
                        GetLevel()->SingleLineCheck(Hit, this, End, refloc, TRACE_MineBlocks,
                                                    GMath_Zero);
                    }
                }
                if (Hit.Actor && Hit.Actor != Actor)
                    continue;
                FLOAT Dist = appSqrt((ActorLocation - Location).SizeSquared());
                Parms.Damage = MyDamageRange ? (1.0f - Dist / MyDamageRange) * MyDamage : MyDamage;
                Parms.HitLocation = FVector(ActorLocation.X, ActorLocation.Y,
                                            ActorLocation.Z + Actor->CollisionHeight * 0.5);
                Parms.PillTag = 0;
                Parms.Momentum = ActorLocation - Location;
                Parms.DamageType = Dist < fDistForBlast ? MyDamageType : 5;
                if (Pawn->SPawnType == SPAWNOFFENSE && Pawn->m_AttackTarget
                    && (FLOAT)fabs(Pawn->m_AttackTarget->Location.Z - Pawn->Location.Z) < 30.0f) {
                    ASPlayerController *Controller =
                        CastCall<ASPlayerController>(Pawn->m_AttackTarget->Controller);
                    if (Controller)
                        CallScriptFunc(Controller, NAME_PawnTakeDamage, &Parms);
                    Controller = CastCall<ASPlayerController>(CastCall<APawn>(Actor)->Controller);
                    if (Controller)
                        CallScriptFunc(Controller, NAME_PawnTakeDamage, &Parms);
                } else if (Pawn->SPawnType == SPAWNDEFENSE && Pawn->m_AttackedBy
                           && (FLOAT)fabs(Pawn->m_AttackedBy->Location.Z - Pawn->Location.Z)
                               < 30.0f) {
                    continue;
                } else {
                    ASPlayerController *Controller =
                        Cast<ASPlayerController>(Cast<APawn>(Actor)->Controller);
                    if (Controller)
                        CallScriptFunc(Controller, NAME_PawnTakeDamage, &Parms);
                }
            } else if (IsKindOf(Actor, ASBasicGamePlayObject::StaticClass())
                       || IsKindOf(Actor, ASExtincteur::StaticClass())) {
                if (IsKindOf(Actor, ASMines::StaticClass()) && ((ASMines *)Actor)->bExploding)
                    continue;
                if (IsKindOf(Actor, ASProjFrag::StaticClass()) && ((ASProjFrag *)Actor)->bExploding)
                    continue;
                GetLevel()->SingleLineCheck(Hit, this, ActorLocation, refloc, TRACE_MineBlocks,
                                            GMath_Zero);
                if (Hit.Actor && Hit.Actor != Actor)
                    continue;
                FVector Momentum = ActorLocation - Location;
                Parms.HitLocation = ActorLocation;
                Parms.Damage = (1.0f - appSqrt(Momentum.SizeSquared()) / MyDamageRange) * MyDamage;
                Parms.Momentum = Momentum;
                if (IsKindOf(Actor, ASExtincteur::StaticClass())) {
                    FRotator Direction = Actor->Rotation;
                    Direction.Yaw = Direction.Yaw + 16384.0;
                    Parms.Momentum = Direction.Vector();
                    Parms.Momentum.Normalize();
                }
                Parms.DamageType = MyDamageType;
                CallScriptFunc(Actor, NAME_TakeDamage, &Parms);
            }
        } else if (IsKindOf(Actor, ASBasePawn::StaticClass()) && DistSquared < Square(ShakeRange)) {
            eventClientShake((ASPlayerController *)((APawn *)Actor)->Controller,
                             Square(ShakeRange) * 50 / DistSquared,
                             Square(ShakeRange) / DistSquared * 2000, 500, 1, 1, 1);
        }
    }
    GetLevel()->DestroyActor(this, 0);
}

// ASMineProx::execExplosion
void ASMineProx::execExplosion(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    Explosion();
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
void Driver_Explosion()
{
    RegisterNative((Native)&ASMineProx::execExplosion);
}
