// versus_sbase_frag_explosion.cpp -- the explosion of a fragmentation grenade

// ULevel::SpawnActor was compiled with FName declared a structure.
struct FName;

#define VERSUS_ROTATION_ELSEWHERE       // defined below
#include "versus_sbase_frag_grenade.h"

#define ANY_PACKAGE ((UObject *)-1)

// FVector::Rotation: the rotation that looks along the vector.
// The brackets round the results of the two helpers decide how the calls below are scheduled.
inline FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)((appAtan2(Y, X)) * ROTATOR_PER_RADIAN);
    R.Pitch = (INT)((appAtan2(Z, (appSqrt(X * X + Y * Y)))) * ROTATOR_PER_RADIAN);
    R.Roll = 0;
    return R;
}

inline INT Square(INT A) { return A * A; }

enum {                                  // names invented
    TRACE_FragBlocks     = 0x20286,
    TRACE_FragPawnBlocks = 0x286
};
enum { SPAWNOFFENSE, SPAWNDEFENSE };

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline FArray::~FArray()
{
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
    }
    ArrayNum = ArrayMax = 0;
}

template<class T> inline TArray<T>::~TArray() { Remove(0, ArrayNum); }

struct ASPlayerController_eventClientShake_Parms {
    INT   Strength;
    INT   Speed;
    INT   FadeOut;
    UBOOL bTilt;
    UBOOL bShake;
    UBOOL bRumble;
};

inline void eventClientShake(AController *Controller, INT Strength, INT Speed, INT FadeOut,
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

// FAKEMATCH: Cast itself, which retail keeps as a call at three of the places below that use it
template<class T> __declspec(noinline) T *CastCall(UObject *Object)
{
    return Cast<T>(Object);
}

// ASProjFrag::Explode: hurts the pawns and objects within range that nothing shields, and shakes
// the view of the pawns that are farther away.
void ASProjFrag::Explode(const FVector &HitLocation, const FVector &HitNormal)
{
    FLOAT RangeSquared = Square(Range);
    INT i = 0;
    FCheckResult Hit(1.0f, 0);
    TTransArray<AActor *> Actors = GetLevel()->Actors;

    if (FragLaunchEmitter) {
        GetLevel()->DestroyActor(FragLaunchEmitter, 0);
        FragLaunchEmitter = 0;
    }

    AActor_eventNotifyNoise_Parms Noise;
    Noise.Loudness = 1.0f;
    CallScriptFunc(this, NAME_NotifyNoise, &Noise);
    for (AController *C = Level->ControllerList; C; C = C->nextController)
        if (C->bIsPlayer)
            C->CheckHearSound(this, 1, SoundExplode, FVector(1.0f, 100.0f, 1.0f), 500.0f, 1, 0);

    // The rotation is that of the place, not of the normal.
    GetLevel()->SpawnActor(ASGrenadeExplosion::StaticClass(), NAME_None, HitLocation,
                           ((FVector &)HitLocation).Rotation(), 0, 0, 0, 0, Instigator);
    GetLevel()->SpawnActor(Cast<UClass>(StaticFindObject(UClass::StaticClass(), ANY_PACKAGE,
                                                         NAME_SBase, NAME_None,
                                                         NAME_SFlareBurnProjector, 0)),
                           NAME_None, (HitNormal + HitLocation) * 15.0f, (-HitNormal).Rotation(),
                           0, 0, 0, 0, Instigator);

    APlayerController_eventPawnTakeDamage_Parms Parms;
    Parms.InstigatedBy = IsKindOf(Owner, ASBasePawn::StaticClass()) ? (APawn *)Owner : 0;
    Parms.PercentDamageRefillable = PercentDamageRefillable;
    bExploding = 1;

    while (i < Actors.Num()) {
        AActor *Actor = Actors(i++);
        if (!Actor || Actor->bHidden || Actor == this)
            continue;
        const FVector &ActorLocation = Actor->Location;
        INT DistSquared = (ActorLocation - Location).SizeSquared();
        if (!Range || DistSquared < RangeSquared) {
            if (IsKindOf(Actor, ASMines::StaticClass()) && ((ASMines *)Actor)->bExploding)
                continue;
            if (IsKindOf(Actor, ASProjFrag::StaticClass()) && ((ASProjFrag *)Actor)->bExploding)
                continue;
            GetLevel()->SingleLineCheck(Hit, this, ActorLocation, Location, TRACE_FragBlocks,
                                        GMath_Zero);
            if (IsKindOf(Actor, ASBasePawn::StaticClass()) && Hit.Time != 1.0f) {
                FLOAT Height = Actor->CollisionHeight * 0.9f;
                FVector End = Actor->Location;
                End.Z += Height;
                GetLevel()->SingleLineCheck(Hit, this, End, Location, TRACE_FragPawnBlocks,
                                            GMath_Zero);
                if (Hit.Time != 1.0f) {
                    End.Z -= Height * 2;
                    GetLevel()->SingleLineCheck(Hit, this, End, Location, TRACE_FragPawnBlocks,
                                                GMath_Zero);
                }
            }
            if (Hit.Actor && Hit.Actor != Actor)
                continue;
            Parms.PillTag = 0;
            FLOAT Dist = (ActorLocation - Location).Size();
            FLOAT DamageDone = Range ? (1.0f - Dist / Range) * Damage : Damage;
            Parms.HitLocation = Actor->Location;
            Parms.HitLocation.Z += Actor->CollisionHeight * 0.5f;
            Parms.Damage = DamageDone;
            if (IsKindOf(Actor, ASBasePawn::StaticClass())) {
                ASBasePawn *Pawn = (ASBasePawn *)Actor;
                Parms.Momentum = ActorLocation - Location;
                Parms.DamageType = Dist < fDistForBlast ? 4 : 5;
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
            } else {
                Parms.DamageType = 4;
                Parms.Momentum = ActorLocation - Location;
                CallScriptFunc(Actor, NAME_TakeDamage, &Parms);
            }
        } else if (IsKindOf(Actor, ASBasePawn::StaticClass()) && DistSquared < Square(ShakeRange)) {
            eventClientShake(((APawn *)Actor)->Controller, Square(ShakeRange) * 50 / DistSquared,
                             Square(ShakeRange) / DistSquared * 2000, 500, 1, 1, 1);
        }
    }
    GetLevel()->DestroyActor(this, 0);
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
extern const FVector *GMathZero;
void Driver_FragExplosion(ASProjFrag *Grenade, FVector *V)
{
    Escape(&GMathZero);
    Grenade->ASProjFrag::Explode(V[0], V[1]);
}
