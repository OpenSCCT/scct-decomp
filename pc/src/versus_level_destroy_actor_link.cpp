// versus_level_destroy_actor_link.cpp -- bodies ULevel::DestroyActor needs in the link
//
// Not a reconstruction and never a unit: the link takes register conventions from these bodies.
#include "versus_level_collision_layout.h"

inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return !StateFrame || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - 300)));
}

// 0x118000
__declspec(noinline) INT ULevel::GetActorIndex(AActor *Actor)
{
    for (INT i = 0; i < Actors.Num(); i++)
        if (Actors(i) == Actor)
            return i;
    return -1;
}

// 0x40430
__declspec(noinline) void UObject::eventEndState()
{
    ProcessEvent(FindFunctionChecked(NAME_EndState, 0), 0, 0);
}

// 0x11de30
__declspec(noinline) void AActor::eventDestroyed()
{
    if (IsProbing(NAME_Destroyed))
        ProcessEvent(FindFunctionChecked(NAME_Destroyed, 0), 0, 0);
}

struct AActor_eventLostChild_Parms {
    AActor *Other;
};

// 0x92810
__declspec(noinline) void AActor::eventLostChild(AActor *Other)
{
    if (IsProbing(NAME_LostChild)) {
        AActor_eventLostChild_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_LostChild, 0), &Parms, 0);
    }
}

// 0x57660
template<> __declspec(noinline) UBOOL TArray<AActor *>::FindItem(AActor *const &Item,
                                                                 INT &Index) const
{
    for (Index = 0; Index < Num(); Index++)
        if ((*this)(Index) == Item)
            return 1;
    return 0;
}

void DropFromLeaf(ULevel *Level, INT Leaf, AActor *Actor);      // name invented

// FAKEMATCH: the original is 0x90de0, which takes the actor out of the lists of its leaves
__declspec(noinline) void AActor::ClearRenderData()
{
    RenderRevision++;
    if (LatentFloat)
        for (INT i = 0; i < Leaves.Num(); i++)
            DropFromLeaf(XLevel, Leaves(i), this);
}

UBOOL IsOfListedClass(AActor *Actor);   // name invented

// The level's lists of actors of the classes it ticks on their own, and which of them have gaps.
struct FLevelLists {
    BYTE             unk_0[0x5c];
    TArray<AActor *> First;
    BYTE             unk_68[0xdc - 0x68];
    TArray<AActor *> Last;
    BYTE             unk_e8[0x138 - 0xe8];
    DWORD            Gaps;
};

INT FindActorInList(TArray<AActor *> &List, AActor *const &Actor);     // name invented

inline INT FindActor(TArray<AActor *> &List, AActor *const &Actor)
{
    for (INT i = 0; i < List.Num(); i++)
        if (List(i) == Actor)
            return i;
    return -1;
}

// FAKEMATCH: the original is 0xf5250, which looks through nine lists by the actor's class
__declspec(noinline) void ULevel::RemoveFromLists(AActor *Actor)
{
    FLevelLists *Lists = (FLevelLists *)this;
    INT Index = FindActor(Lists->Last, Actor);
    if (Index != -1) {
        Lists->Last(Index) = 0;
        Lists->Gaps |= 0x800;
    }
    if (IsOfListedClass(Actor)) {
        Index = FindActorInList(Lists->First, Actor);
        if (Index != -1) {
            Lists->First(Index) = 0;
            Lists->Gaps |= 8;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_DestroyActorLink(ULevel *Level, AActor *Actor)
{
    Actor[0].ClearRenderData();
    Escape(Actor);
    Actor[1].ClearRenderData();
    Level[0].RemoveFromLists(Actor);
    Escape(Level);
    Level[1].RemoveFromLists(Actor + 1);
    Escape(Level);
}
