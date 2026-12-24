// cheat_manager.cpp -- UCheatManager, the script commands of the cheat mode
#include "../level/level.h"
#include "../script/script_frame.h"
#include "cheat_manager.h"

// UCheatManager::GetNumActors: how many places the list of actors has. The name is that of the native.
INT UCheatManager::GetNumActors(AActor *Pawn)
{
    if (Pawn)
        return Pawn->GetLevel()->Actors.Num();
    return 0;
}

// UCheatManager::GetActorForIndex: an actor of the level by its number, or none. The name is that of the native.
AActor *UCheatManager::GetActorForIndex(AActor *Pawn, INT Index)
{
    if (Index < Pawn->GetLevel()->Actors.Num())
        return Pawn->GetLevel()->Actors(Index);
    return 0;
}

// UCheatManager::execGetNumActors: how many places the list of actors has. The name comes from the
// native table.
void UCheatManager::execGetNumActors(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Pawn);
    P_FINISH;

    *(INT *)Result = GetNumActors(Pawn);
}

// UCheatManager::execGetActorForIndex: an actor of the level by its number. The name comes from the
// native table.
void UCheatManager::execGetActorForIndex(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Pawn);
    P_GET_INT(Index);
    P_FINISH;

    *(AActor **)Result = GetActorForIndex(Pawn, Index);
}
