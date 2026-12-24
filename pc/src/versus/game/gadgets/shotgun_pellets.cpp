// shotgun_pellets.cpp -- one shot of the shotgun: nine pellets in a fixed pattern

#define VERSUS_VECTOR_IS_ZERO_CALLED   // defined below
#include "../../math/core_math.h"

#include "defense_layout.h"

// FAKEMATCH: the original is the plain inline member of versus/math/core_math.h. Retail expands it here
// although the inliner's budget is spent, which __forceinline stands for.
__forceinline UBOOL FVector::IsZero() const { return X == 0.0f && Y == 0.0f && Z == 0.0f; }
#include "../../core/core_globals.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(sqrt, memset)
inline FLOAT appFrand() { return rand() / 32768.0f; }

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

inline UObject *UObject::FindInStateOrClass(FName InName, INT Global)
{
    if (StateFrame && StateFrame->StateNode && !Global) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash,
                                         InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    return Found && (Found->GetClass()->ClassCastFlags & CLASS_IsAUFunction)
        ? (UFunction *)Found : 0;
}

// UObject::FindFunctionChecked in line. Name invented.
inline UFunction *FindFunctionInline(UObject *Object, FName InName, INT Global)
{
    if (!GIsScriptable)
        return 0;
    return CastFunction(Object->FindInStateOrClass(InName, Global));
}

struct AActor_eventTakeDamage_Parms {
    INT     Damage;
    APawn  *EventInstigator;
    FVector HitLocation;
    FVector Momentum;
    BYTE    DamageType;
    INT     PillTag;
};

__forceinline void AActor::eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                                    FVector Momentum, BYTE DamageType, INT PillTag)
{
    AActor_eventTakeDamage_Parms Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    ProcessEvent(FindFunctionInline(this, NAME_TakeDamage, 0), &Parms, 0);
}

// The controllers' PawnTakeDamage.
class AControllerEvents : public UObject {
public:
    void eventPawnTakeDamage(INT Damage, APawn *InstigatedBy, FVector HitLocation, FVector Momentum,
                             BYTE DamageType, INT PillTag, INT PercentDamageRefillable);
};

class AMover : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline FLOAT GetDistance(const FVector &A, const FVector &B)
{
    return appSqrt((A - B).SizeSquared());
}

// What the surface a pellet hit is made of.
struct FHitMaterial {
    BYTE unk_0[0x48];
    BYTE SurfaceType;
};

enum { SURFACE_PassThrough = 0x19 };    // name invented

__forceinline DWORD ASWeaponDefense_Shotgun::GetDamage(FLOAT Distance)
{
    if (Distance < DistCac)
        return BaseDamage * CMax;
    if (Distance < DistMed)
        return BaseDamage * ((CoefMed - CoefCaC) / (DistMed - DistCac) * (Distance - DistCac)
                             + CoefCaC);
    if (Distance < DistLoin)
        return BaseDamage * ((CoefMin - CoefMed) / (DistLoin - DistMed) * (Distance - DistMed)
                             + CoefMed);
    return BaseDamage * CoefMin;
}

// One pellet: traces it, goes on through a surface that lets shots pass, and adds what it hit to
// the list of victims. Name invented.
#define PELLET(Ratio) \
    Hit = TraceBone(End, Start, true, false); \
    if (Hit.Time < 1.0f) { \
        Nearest = Min((INT)GetDistance(Hit.Location, Start), Nearest); \
        Farthest = Max((INT)GetDistance(Hit.Location, Start), Farthest); \
        if (Hit.Material && ((FHitMaterial *)Hit.Material)->SurfaceType == SURFACE_PassThrough) \
            Hit = TraceBone(End, Hit.Location - Hit.Normal * 16.0f, true, false); \
        if (Hit.Actor) { \
            Distance = GetDistance(Hit.Location, Start); \
            DWORD Damage = GetDamage(Distance) * Ratio; \
            for (i = 0; i < Count; i++) \
                if (Actors[i] == Hit.Actor) \
                    break; \
            if (i < Count) { \
                if (Damage > Damages[i]) { \
                    Damages[i] = Damage; \
                    PillTags[i] = Hit.PillTag; \
                    HitLocations[i] = Hit.Location; \
                } \
            } else { \
                Damages[Count] = Damage; \
                PillTags[Count] = Hit.PillTag; \
                HitLocations[Count] = Hit.Location; \
                Actors[Count] = Hit.Actor; \
                Count++; \
            } \
        } \
    }

// ASWeaponDefense_Shotgun::execTraceFire
// FAKEMATCH: the original is 0x1b9d00 without two things that only steer the order of x87 operands:
// the reference Up, a second name for Coords.ZAxis used in one expression, and the statement End.X
// after the first end point, whose value nothing uses. What the original had there is not known.
void ASWeaponDefense_Shotgun::execTraceFire(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(Accuracy);
    P_GET_FLOAT(YOffset);
    P_GET_FLOAT(ZOffset);
    FVector TraceStartLocation(0.0f, 0.0f, 0.0f);
    Stack.Step(Stack.Object, &TraceStartLocation);
    P_FINISH;

    if (!Instigator || !Instigator->Controller)
        return;
    FCoords Coords = GMath.UnitCoords / AccurateRotation;
    FVector &Up = Coords.ZAxis;
    FVector Eyes;
    UBOOL bOnStillMover;
    APawn *Shooter = Instigator;
    AActor *Base = Shooter->Base;
    if (Base && Base->IsA(AMover::StaticClass()) && Base->Velocity.IsZero()) {
        bOnStillMover = 1;
        if (Shooter->bIsCrouched)
            Eyes = Shooter->Location + *GMath_UnitZ.Vector * 48.0f;
        else
            Eyes = Shooter->Location + *GMath_UnitZ.Vector * 55.0f;
    } else {
        bOnStillMover = 0;
        Eyes = Shooter->Location + Shooter->EyeHeight * *GMath_UnitZ.Vector + Shooter->WalkBob;
    }
    FVector End;
    End = Eyes + Coords.YAxis * ((appFrand() - 0.5) * Accuracy) * ShootingRange * 0.067f
        + Up * ((appFrand() - 0.5) * Accuracy) * ShootingRange * 0.067f
        + ShootingRange * Coords.XAxis;
    End.X;
    FVector Start;
    if (bOnStillMover) {
        if (TraceStartLocation.IsZero())
            Start = Eyes;
        else
            Start = TraceStartLocation;
    } else {
        if (TraceStartLocation.IsZero())
            Start = GetMuzzleLocation();
        else
            Start = TraceStartLocation;
    }
    FVector HitLocations[9];
    INT PillTags[9];
    INT Nearest = ShootingRange;
    AActor *Actors[9];
    memset(Actors, 0, sizeof(Actors));
    DWORD Damages[9];
    memset(Damages, 0, sizeof(Damages));
    INT Count = 0;
    INT Farthest = 0;
    INT i;
    FLOAT Distance;
    FCheckResult Hit;

    PELLET(1.0f)
    End += Coords.ZAxis * ShootingRange * 0.194f;

    PELLET(0.3f)
    End -= Coords.ZAxis * 2.0f * ShootingRange * 0.194f;

    PELLET(0.3f)
    End += (Coords.YAxis + Coords.ZAxis) * ShootingRange * 0.194f;

    PELLET(0.3f)
    End -= Coords.YAxis * 2.0f * ShootingRange * 0.194f;

    PELLET(0.3f)
    End += (Coords.YAxis + Coords.ZAxis) * ShootingRange * 0.097f;

    PELLET(0.5f)
    End += Coords.YAxis * ShootingRange * 0.194f;

    PELLET(0.5f)
    End -= Coords.ZAxis * ShootingRange * 0.194f;

    PELLET(0.5f)
    End -= Coords.YAxis * ShootingRange * 0.194f;

    PELLET(0.5f)

    if (Farthest > Nearest + 200)
        Farthest = Nearest + 200;
    ((ASWeaponDefenseDummy_Shotgun *)Dummy)->MaxProjDistance = Farthest;
    ((ASWeaponDefenseDummy_Shotgun *)Dummy)->MinProjDistance = Nearest;
    for (i = 0; i < Count; i++) {
        DWORD Damage = Damages[i];
        if (Damage >= 1) {
            if (IsKindOf(Actors[i], ASBasePawn::StaticClass()))
                ((AControllerEvents *)((ASBasePawn *)Actors[i])->Controller)->eventPawnTakeDamage(
                    Damage, Instigator, HitLocations[i], (HitLocations[i] - Eyes) * 1000.0f,
                    MyDamageType, PillTags[i], PercentDamageRefillable);
            else
                Actors[i]->eventTakeDamage(Damage, Instigator, HitLocations[i],
                                       (HitLocations[i] - Eyes) * 1000.0f, MyDamageType, 0);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void RegisterShotgunNative(void (ASWeaponDefense_Shotgun::*Native)(FFrame &, void *const));
void Driver_ShotgunTraceFire()
{
    RegisterShotgunNative(&ASWeaponDefense_Shotgun::execTraceFire);
}

struct AController_eventPawnTakeDamage_Parms {
    INT     Damage;
    APawn  *InstigatedBy;
    FVector HitLocation;
    FVector Momentum;
    BYTE    DamageType;
    INT     PillTag;
    INT     PercentDamageRefillable;
};

// The controllers' eventPawnTakeDamage (0x1861c0)
// FAKEMATCH: the original is the script event call AController::eventPawnTakeDamage, 0x1861c0
__declspec(noinline) void AControllerEvents::eventPawnTakeDamage(
    INT Damage, APawn *InstigatedBy, FVector HitLocation, FVector Momentum, BYTE DamageType,
    INT PillTag, INT PercentDamageRefillable)
{
    AController_eventPawnTakeDamage_Parms Parms;
    Parms.Damage = Damage;
    Parms.InstigatedBy = InstigatedBy;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    Parms.PercentDamageRefillable = PercentDamageRefillable;
    ProcessEvent(FindFunctionChecked(NAME_PawnTakeDamage, 0), &Parms, 0);
}
