// cam_network_fire.cpp -- the shot of a network camera's shocker

#include "cam_network_fire.h"
#include "../../math/core_random.h"

extern "C" __declspec(dllimport) int __cdecl rand();

// appFrand: a random number from 0 to 1.
inline FLOAT appFrand()
{
    return rand() * InvRandMax;
}

// ServerFire: hurts what the camera points at; anything of the world also shows an impact.
void ASCamNetwork::execServerFire(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Unused);    // the script passes a value of four bytes that nothing reads
    P_FINISH;

    FVector Start = Location;
    FCoords Coords = GMath.UnitCoords / Rotation;
    *(UBOOL *)Result = 1;
    if (aUsedByPawn) {
        if (((ASPAWNDEFENSE *)aUsedByPawn)->bLaserOn)
            Start += Coords.XAxis * 20.0f - Coords.YAxis * 11.0f + Coords.ZAxis * 11.0f;
        else
            Start += Coords.XAxis * 20.0f;

        FVector End = Start + Rotation.Vector() * 15000.0f;
        FCheckResult Hit = TraceBone(End, Start, 1, 1);
        if (Hit.Actor) {
            if (Hit.Actor->bWorldGeometry) {
                if (Hit.Actor->IsA(ASBasicGamePlayObject::StaticClass())
                    && ((ASBasicGamePlayObject *)Hit.Actor)->bDamageable)
                    Hit.Actor->eventTakeDamage(BaseDamage, aUsedByPawn, Hit.Location,
                                               -Hit.Normal * 1000.0f, SDTStickyShocker,
                                               Hit.PillTag);
                FRotator Facing = Hit.Normal.Rotation();
                Facing.Roll = (INT)(appFrand() * 65536.0f);
                if (Hit.Material) {
                    switch (((UMaterial *)Hit.Material)->SurfaceType) {
                    default:
                        Level->ImpactManager->eventAddImpact(ASImpactEffectShocker::StaticClass(),
                                                             Hit.Location + Hit.Normal, Facing);
                        break;
                    case SURFACE_MetalHard:
                    case SURFACE_MetalReverb:
                    case SURFACE_MetalSheet:
                        Level->ImpactManager->eventAddImpact(
                            ASImpactEffectShockerMetal::StaticClass(), Hit.Location + Hit.Normal,
                            Facing);
                        break;
                    }
                }
            } else if (!Hit.Actor->IsA(ASBasePawn::StaticClass())) {
                Hit.Actor->eventTakeDamage(BaseDamage, aUsedByPawn, Hit.Location,
                                           -Hit.Normal * 1000.0f, SDTStickyShocker, Hit.PillTag);
            } else {
                ((APawn *)Hit.Actor)->Controller->eventPawnTakeDamage(
                    0, aUsedByPawn, Hit.Location, (Hit.Location - Start) * 1000.0f,
                    SDTStickyShocker, Hit.PillTag, 0);
            }
        }
    }
}

// The link reads the functions below as context. Other sources record them.

extern "C" double atan2(double, double);

// TakeDamage
__declspec(noinline) void AActor::eventTakeDamage(INT Damage, APawn *EventInstigator,
                                                  FVector HitLocation, FVector Momentum,
                                                  BYTE DamageType, INT PillTag)
{
    struct FParms {
        INT     Damage;
        APawn  *EventInstigator;
        FVector HitLocation;
        FVector Momentum;
        BYTE    DamageType;
        INT     PillTag;
    } Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    ProcessEvent(FindFunctionChecked(NAME_TakeDamage, 0), &Parms, 0);
}

// PawnTakeDamage
__declspec(noinline) void AController::eventPawnTakeDamage(INT Damage, APawn *EventInstigator,
                                                           FVector HitLocation, FVector Momentum,
                                                           BYTE DamageType, INT PillTag,
                                                           INT PercentDamageRefillable)
{
    struct FParms {
        INT     Damage;
        APawn  *EventInstigator;
        FVector HitLocation;
        FVector Momentum;
        BYTE    DamageType;
        INT     PillTag;
        INT     PercentDamageRefillable;
    } Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    Parms.PercentDamageRefillable = PercentDamageRefillable;
    ProcessEvent(FindFunctionChecked(NAME_PawnTakeDamage, 0), &Parms, 0);
}

// AddImpact
__declspec(noinline) void ASImpactManager::eventAddImpact(UClass *EffectClass, FVector Location,
                                                          FRotator Rotation)
{
    struct FParms {
        UClass  *EffectClass;
        FVector  Location;
        FRotator Rotation;
    } Parms;
    Parms.EffectClass = EffectClass;
    Parms.Location = Location;
    Parms.Rotation = Rotation;
    ProcessEvent(FindFunctionChecked(NAME_AddImpact, 0), &Parms, 0);
}

// FVector::Rotation: the pitch and yaw a vector points at.
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator Result;
    Result.Yaw = (INT)((FLOAT)atan2(Y, X) * 10430.378f);
    Result.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * 10430.378f);
    Result.Roll = 0;
    return Result;
}

// FCoords::operator/ (recorded elsewhere).
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    return FCoords(*this) /= R;
}
