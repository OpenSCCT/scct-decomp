// torch_laser_level.h -- what the laser gadget asks of the level
#ifndef VERSUS_GAME_GADGETS_TORCH_LASER_LEVEL_H
#define VERSUS_GAME_GADGETS_TORCH_LASER_LEVEL_H

// The level's functions were compiled with FName declared a structure.
class FName;

#include "../objects/actor_layout.h"

#define ANY_PACKAGE ((UObject *)-1)

// Compiled out of line in its own unit.
template<> UClass *Cast<UClass>(UObject *Object);

// Engine.Level; only the calls below are declared.
class ULevel : public UObject {
public:
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);
    // FAKEMATCH: the original is an ordinary member; __stdcall stands for the convention the link
    // chose, which passes the level on the stack.
    UBOOL __stdcall DestroyActor(AActor *Actor, UBOOL bNetForce);
};

#endif // VERSUS_TORCH_LASER_LEVEL_H
