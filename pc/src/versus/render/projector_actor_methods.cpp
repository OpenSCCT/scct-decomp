// projector_actor_methods.cpp -- AProjector overrides that attach and detach the projector
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../actor/projectors.h"

// AProjector::Destroy
void AProjector::Destroy()
{
    Detach(1);
    AActor::Destroy();
}

// AProjector::UnkFunc_109a78f0 -- guess: a per-frame update that applies to one kind of actor
void AProjector::TickSpecial(FLOAT DeltaSeconds)
{
    if (Physics == 3)
        CalcMatrix();
}
