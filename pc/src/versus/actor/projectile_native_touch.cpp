// w4_item_0054.cpp -- AProjectile::execExplode and AProjectile::execNativeTouch

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "mover.h"
#include "projectile.h"
#include "../object/uclass.h"
#include "../script/frame.h"


struct FGuid;

__forceinline UBOOL UObject::IsA(UClass *SomeBase) const
{
    return (!SomeBase || Class == SomeBase) ? 1 : ((Class->PrimeProduct % SomeBase->Prime) == 0);
}

#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Engine.Mover (PrivateStaticClass at 0x10cc1680; super class of ASLift and ASLiftDoor)

// AProjectile::execExplode
void AProjectile::execExplode(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(HitLocation);
    P_GET_VECTOR(HitNormal);
    P_FINISH;
    Explode(HitLocation, HitNormal);
}

// AProjectile::execNativeTouch
void AProjectile::execNativeTouch(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Other);
    P_GET_VECTOR(HitLocation);
    P_GET_VECTOR(HitNormal);
    P_FINISH;
    if (Other && (Other->bProjTarget || (Other->bBlockActors && Other->bBlockPlayers)))
    {
        if (Velocity.IsZero() || Other->IsA(AMover::StaticClass()))
        {
            ProcessTouch(Other, HitLocation, HitNormal);
            return;
        }
        ProcessTouch(Other, HitLocation, HitNormal);
    }
}
