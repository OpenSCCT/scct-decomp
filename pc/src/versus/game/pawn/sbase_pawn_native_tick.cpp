// sbase_pawn_native_tick.cpp -- what an SBasePawn does every tick

#define VERSUS_VECTOR_NEGATE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#include "sbase_pawn_mesh_channels.h"
#include "../../math/core_math.h"

#include "sbase_pawn_moves.h"

#define ANY_PACKAGE ((UObject *)-1)
#define CHANNEL_NoVelocity 17               // name invented

// Whether Object is of a class or of one made from it. A class's product of primes is divisible by
// the prime of each class it is made from.
inline UBOOL IsKindOf(UObject *Object, UClass *SomeBase)
{
    return (!SomeBase || Object->Class == SomeBase)
        ? 1
        : Object->Class->PrimeProduct % SomeBase->Prime == 0;
}

// ASBasePawn::execNativeTick: script native NativeTick( float DeltaTime ). Lets a poisoned pawn
// lose its health, lets an attacker that stands still get some back, and ends the glow of
// phosphorescent paint.
void ASBasePawn::execNativeTick(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;

    if (Velocity.X != 0.f || Velocity.Y != 0.f || Velocity.Z != 0.f) {
        Mesh->MeshGetInstance(this);
        if (MeshInstance->GetActiveAnimRate(CHANNEL_NoVelocity) > 0.f)
            ((USkeletalMeshInstance *)MeshInstance)->BlendToAlpha(CHANNEL_NoVelocity, 0.f, .3f);
    }

    if (Role == ROLE_Authority) {
        INT OldHealth;
        if (bPoisonned && (OldHealth = Health) > 0) {
            FLOAT Lost = DeltaTime * fPoisonned_HealthLostPerSecond;
            if (OldHealth >= (INT)(bHealthDecrease - Lost * 2.f)) {
                bHealthDecrease -= Lost;
                Health = (INT)bHealthDecrease;
                if (Health <= 0) {
                    bPoisonned = 0;
                    Health = 1;
                    Controller->eventPawnTakeDamage(1500, PoisonnedBy ? PoisonnedBy : Instigator,
                                                    Location, -((const FVector &)GMath_UnitZ), 5, 3, 0);
                }
            } else if (OldHealth < (INT)bHealthDecrease) {
                bHealthDecrease = OldHealth;
            }
        } else {
            bHealthDecrease = Health;
            if (IsKindOf(this, ASPawnAttaque::StaticClass()) && Health > 0 && Health < 100) {
                ASPawnAttaque *Attacker = (ASPawnAttaque *)this;
                if (Velocity.SizeSquared() < .01f && !bLyingOnGround) {
                    FLOAT OldRefill = Attacker->HealthRefill;
                    Attacker->HealthRefill += DeltaTime;
                    if (Attacker->HealthRefill > Attacker->MinTimeHealthRefill
                        && (INT)Attacker->HealthRefill > (INT)OldRefill) {
                        INT Points = Min(Attacker->NbPointsRefilledPerSecond,
                                         Attacker->NbPointsRefillable);
                        Health += Points;
                        if (Health > 100)
                            Health = 100;
                        Attacker->NbPointsRefillable -= Points;
                        Attacker->BloodDropStartTime = 0.f;
                    }
                } else {
                    Attacker->HealthRefill = 0.f;
                }
            }
        }
    }

    if (PhosphoSkinTime > 0.f && Level->TimeSeconds > PhosphoSkinTime) {
        eventRestoreSkins();
        PhosphoSkinTime = 0.f;
        Skins.Empty();
        if (SPawnType == 0
            && ((ASPlayerController *)Level->LocalPlayerController)->SPawnType == 0) {
            Skins.Add(1);
            if (!MAT_SelfIlluminated)
                MAT_SelfIlluminated = (UMaterial *)StaticFindObject(
                    UMaterial::StaticClass(), ANY_PACKAGE, NAME_SPersoTextures, NAME_alpha_ATT02,
                    NAME_HEAT_SN02_SI, 0);
            Skins(0) = MAT_SelfIlluminated;
        }
    }
}

// Link context, not a unit: it gives the calls the register conventions retail uses.

// The link reads the functions below as context. Other sources record them.

// AController::eventPawnTakeDamage (recorded elsewhere): calls the script event PawnTakeDamage.
void AController::eventPawnTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                                      FVector Momentum, BYTE DamageType, INT PillTag,
                                      INT PercentDamageRefillable)
{
    struct FParms {
        INT Damage;
        APawn *EventInstigator;
        FVector HitLocation;
        FVector Momentum;
        BYTE DamageType;
        INT PillTag;
        INT PercentDamageRefillable;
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

// FVector::SizeSquared (recorded elsewhere).
__declspec(noinline) FLOAT FVector::SizeSquared() const
{
    return X * X + Y * Y + Z * Z;
}
