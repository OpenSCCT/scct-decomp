// versus_actor_list_natives.cpp -- AActor's script iterators over the level's actor lists
#include "versus_actor_iterators.h"

// AActor::execAllActors
void AActor::execAllActors(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->Actors, Stack, Result);
}

// AActor::execAllPawns
void AActor::execAllPawns(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->Pawns, Stack, Result);
}

// AActor::execAllPlayerControllers
void AActor::execAllPlayerControllers(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->PlayerControllers, Stack, Result);
}

// AActor::execAllObjectives
void AActor::execAllObjectives(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->Objectives, Stack, Result);
}

// AActor::execAllInfos
void AActor::execAllInfos(FFrame &Stack, RESULT_DECL)
{
    IterateAllActors(XLevel->Infos, Stack, Result);
}

// AActor::execDynamicActors
void AActor::execDynamicActors(FFrame &Stack, RESULT_DECL)
{
    IterateDynamicActors(XLevel->Actors, XLevel->iFirstDynamicActor, Stack, Result);
}

// AActor::execDynamicPawns
void AActor::execDynamicPawns(FFrame &Stack, RESULT_DECL)
{
    IterateDynamicActors(XLevel->Pawns, 0, Stack, Result);
}

// AActor::execDynamicPlayerControllers
void AActor::execDynamicPlayerControllers(FFrame &Stack, RESULT_DECL)
{
    IterateDynamicActors(XLevel->PlayerControllers, 0, Stack, Result);
}

// AActor::execDynamicInfos
void AActor::execDynamicInfos(FFrame &Stack, RESULT_DECL)
{
    IterateDynamicActors(XLevel->Infos, 0, Stack, Result);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_ListNatives(void (AActor::**Out)(FFrame &, RESULT_DECL))
{
    Escape(GNatives);
    Escape(&AActor::PrivateStaticClass);
    Out[0] = &AActor::execAllActors;
    Out[1] = &AActor::execAllPawns;
    Out[2] = &AActor::execAllPlayerControllers;
    Out[3] = &AActor::execAllObjectives;
    Out[4] = &AActor::execAllInfos;
    Out[5] = &AActor::execDynamicActors;
    Out[6] = &AActor::execDynamicPawns;
    Out[7] = &AActor::execDynamicPlayerControllers;
    Out[8] = &AActor::execDynamicInfos;
}
