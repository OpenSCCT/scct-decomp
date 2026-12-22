// versus_actor_spawn_tagged_link.cpp -- AActor::SpawnTagged kept a call, as link context
//
// Never a unit of its own. The recorded source is versus_actor_spawn_tagged.cpp.
struct FName;

#include "versus_sbase_launchers_layout.h"

// FAKEMATCH: the original is AActor::SpawnTagged, 0x920b0, which the link does not expand here
__declspec(noinline) AActor *AActor::SpawnTagged(UClass *SpawnClass, AActor *SpawnOwner,
                                                 FName SpawnTag, FVector SpawnLocation,
                                                 FRotator SpawnRotation)
{
    if (SpawnClass) {
        AActor *Spawned = GetLevel()->SpawnActor(SpawnClass, NAME_None, SpawnLocation,
                                                 SpawnRotation, 0, 0, 0, SpawnOwner, Instigator);
        if (Spawned && SpawnTag != NAME_None)
            Spawned->Tag = SpawnTag;
        return Spawned;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SpawnTaggedLink(AActor *A, UClass **C, FName Tag, FVector *L, FRotator *R)
{
    Escape(A->SpawnTagged(C[0], A, Tag, L[0], R[0]));
    Escape(A->SpawnTagged(C[1], A->Owner, NAME_None, L[1], R[1]));
}
