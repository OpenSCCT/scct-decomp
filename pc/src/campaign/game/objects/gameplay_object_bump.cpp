// gameplay_object_bump.cpp -- AEGameplayObject::NotifyBump
// The name is that of the virtual function of AActor.

#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../object/class.h"
#include "../../softbody/soft_body_actor.h"
#include "gameplay_object.h"

// VIEW: part of FVector, to be joined with math/core_math.h: the division that changes the vector itself (0x43280).
struct FDividedVector : FVector {
    FVector &operator/=(FLOAT Divisor);
};

// AEGameplayObject::NotifyBump (0x2eef60) -- a thing that falls hurts pawns and objects by its speed and its mass. A pawn
// that runs into a thing on a soft body moves the soft body.
void AEGameplayObject::NotifyBump(AActor *Other, INT Pill)
{
    if (Base && Base->bIsSoftBody && Other->bIsPawn)
        ((AESoftBodyActor *)Base)->VirtualSlot167(this, Other->Velocity / Mass
            + (Location - Other->Location).SafeNormal() * 100.0f);
    if (Physics != PHYS_Falling)
        return AActor::NotifyBump(Other, Pill);
    if (Velocity.Size() < 20.0f)
        return;
    APawn *Thrower = 0;
    if (Owner && Owner->bIsPawn)
        Thrower = (APawn *)Owner;
    else if (Owner && Owner->IsA(AController::StaticClass()))
        Thrower = ((AController *)Owner)->Pawn;
    if (Other->bIsPawn && bIsProjectile) {
        if (Mass >= 40.0f)
            Other->eventTakeDamage(10, Thrower, Location, Velocity, Velocity, 5, Pill);
        if (bIsProjectile)
            bNoCollidePawn = 1;
    } else if (Other->bIsGamePlayObject && Mass >= 40.0f || Other->bIsSoftBody) {
        FLOAT UsualMass = ((AActor *)&AEGameplayObject::StaticClass()->Defaults(0))->Mass;
        FLOAT Damage = Mass / UsualMass * Min(Velocity.Size(), 100.0f);
        FVector Push = Velocity;
        if (Other->bUsePhysic && Other->HavokData)
            ((FDividedVector &)Push) /= 10.0f;
        Other->eventTakeDamage(Damage, Thrower, Location, Velocity, Push, 5, Pill);
    }
    AActor::NotifyBump(Other, Pill);
}
