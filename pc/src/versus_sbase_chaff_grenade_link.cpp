// versus_sbase_chaff_grenade_link.cpp -- the level's spawn function, linked in as context for the
// chaff grenade. Never a unit of its own.
#include "versus_sbase_defense_layout.h"

AActor *SpawnElsewhere(ULevel *Level, FName Name, UBOOL bNoCollisionFail, UBOOL bRemoteOwned,
                       AActor *Owner, APawn *Instigator);
void Escape(void *);
extern INT   GSpawnedIndex;
extern FLOAT GSpawnedX;

// ULevel::SpawnActor (0x11a3d0): only the arguments it reads first, and that it keeps no address.
// FAKEMATCH: the original is recorded from versus_vd6_item_0380.cpp, 0x11a3d0.
__declspec(noinline) AActor *ULevel::SpawnActor(UClass *Class, FName InName,
                                                const FVector &InLocation,
                                                const FRotator &InRotation, AActor *Template,
                                                UBOOL bNoCollisionFail, UBOOL bRemoteOwned,
                                                AActor *InOwner, APawn *InInstigator)
{
    if (Template)
        GSpawnedIndex = Template->Index;
    if (Class)
        GSpawnedIndex = Class->Index;
    GSpawnedX = InLocation.X;
    AActor *Actor = SpawnElsewhere(this, InName, bNoCollisionFail, bRemoteOwned, InOwner,
                                   InInstigator);
    GSpawnedIndex = InRotation.Yaw;
    return Actor;
}

// Scaffolding for the link: two calls with every argument different.
void Driver_SpawnActor(ULevel *Level, ULevel *Other, AActor *A, AActor *B)
{
    Escape(Level->SpawnActor(A->Class, A->Tag, A->Location, A->Rotation, B, A->NetTag, B->NetTag,
                             A, (APawn *)B));
    Escape(Other->SpawnActor(B->Class, B->Tag, B->Velocity, B->Rotation, A, B->NetTag, A->NetTag,
                             B, (APawn *)A));
}
