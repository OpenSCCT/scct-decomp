// versus_actor_view_rotation.cpp -- AActor::GetViewRotation
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"

// Whether Object is of a class or of one made from it. A class's product of
// primes is divisible by the prime of each class it is made from.
inline UBOOL IsKindOf(UObject *Object, UClass *SomeBase)
{
    if (!SomeBase || Object->Class == SomeBase)
        return 1;
    return Object->Class->PrimeProduct % SomeBase->Prime == 0;
}

// AActor::GetViewRotation: where the actor looks; for a pawn, where its controller does.
__declspec(noinline) FRotator AActor::GetViewRotation()
{
    return IsKindOf(this, APawn::StaticClass()) && ((APawn *)this)->Controller
        ? ((APawn *)this)->Controller->Rotation : Rotation;
}

// Scaffolding for the link, not part of the unit.
void Driver_GetViewRotation(AActor **Actors, FRotator *Rotations)
{
    Rotations[0] = Actors[0]->GetViewRotation();
    Rotations[1] = Actors[1]->GetViewRotation();
    Rotations[2] = Actors[2]->GetViewRotation();
    Rotations[3] = Actors[3]->GetViewRotation();
    Rotations[4] = Actors[4]->GetViewRotation();
}
