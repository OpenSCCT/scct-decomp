// level_destroy_actor.cpp -- ULevel::DestroyActor

#include "../collision/level_collision_layout.h"
#include "../object/object_destroy.h"
#include "../net/channels.h"
#include "../net/net_driver.h"

class APlayerController : public AController {
public:
    BYTE     unk_controller[0x4a4 - sizeof(AController)];
    UPlayer *Player;
};

enum { ROLE_Authority = 4 };

// What the engine keeps at +0x34. Its class is not identified; only the slot this file calls.
class UEngineSubsystem : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void NotifyActorDestroyed(AActor *Actor);       // name invented
};

class UEngine : public UObject {
public:
    BYTE              unk_28[0x34 - 0x28];
    UEngineSubsystem *Subsystem;
};

// The casts are functions of their own, 0xb0830 and 0xf22a0.
template<> APlayerController *Cast<APlayerController>(UObject *Object);
template<> UNetConnection *Cast<UNetConnection>(UObject *Object);

// ULevel::DestroyActor
UBOOL ULevel::DestroyActor(AActor *Actor, UBOOL bNetForce)
{
    if (Actor->bStatic || Actor->bNoDelete)
        return 0;
    if (Actor->bDeleteMe)
        return 1;
    if (Actor->Role != ROLE_Authority && !bNetForce && !Actor->bNetTemporary)
        return 0;

    // A player's actor goes away once the connection has closed.
    if (Actor->bIsAPlayerController) {
        APlayerController *Controller = Cast<APlayerController>(Actor);
        if (Controller) {
            UNetConnection *Connection = Cast<UNetConnection>(Controller->Player);
            if (Connection && Connection->Channels[0] && Connection->State != USOCK_Closed) {
                Connection->Channels[0]->Close();
                return 0;
            }
        }
    }

    INT iActor = GetActorIndex(Actor);
    Actor->bPendingDelete = 1;

    if (Actor->StateFrame && Actor->StateFrame->StateNode) {
        Actor->eventEndState();
        if (Actor->bDeleteMe)
            return 1;
    }
    Actor->eventDestroyed();
    Actor->NotifyDestroyed();

    if (Actor->Base) {
        Actor->SetBase(0, GMath_UnitZ, 1);
        if (Actor->bDeleteMe)
            return 1;
    }
    if (Actor->Attached.Num() > 0) {
        for (INT i = 0; i < Actor->Attached.Num(); i++)
            if (Actor->Attached(i))
                Actor->Attached(i)->SetBase(0, GMath_UnitZ, 1);
    }
    if (Actor->bDeleteMe)
        return 1;

    INT Index = 0;
    for (INT i = 0; i < Actor->Touching.Num(); i++) {
        AActor *Other = Actor->Touching(i);
        if (Other && Other->Touching.FindItem(Actor, Index)) {
            Actor->EndTouch(Other, 1);
            i--;
            if (Actor->bDeleteMe)
                return 1;
        }
    }

    if (Actor->Owner) {
        Actor->Owner->eventLostChild(Actor);
        if (Actor->bDeleteMe)
            return 1;
    }
    if (NetDriver)
        NetDriver->NotifyActorDestroyed(Actor);
    if (Hash && Actor->bCollideActors)
        Hash->RemoveActor(Actor);
    Actor->ClearRenderData();

    Actors(iActor) = 0;
    bDestroyedActors = 1;
    Actor->bDeleteMe = 1;
    RemoveFromLists(Actor);
    if (Engine->Subsystem)
        Engine->Subsystem->NotifyActorDestroyed(Actor);
    Actor->ConditionalDestroy();

    Actor->Deleted = FirstDeleted;
    FirstDeleted = Actor;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_DestroyActor(ULevel *Level, AActor *Actor)
{
    if (Level->DestroyActor(Actor, 1))
        Escape(Actor);
    if (Level->DestroyActor(Actor->Owner))
        Escape(Level);
}

// The link reads the functions below as context. Other sources record them.

inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return !StateFrame || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - 300)));
}

// ULevel::GetActorIndex
__declspec(noinline) INT ULevel::GetActorIndex(AActor *Actor)
{
    for (INT i = 0; i < Actors.Num(); i++)
        if (Actors(i) == Actor)
            return i;
    return -1;
}

// UObject::eventEndState
__declspec(noinline) void UObject::eventEndState()
{
    ProcessEvent(FindFunctionChecked(NAME_EndState, 0), 0, 0);
}

// AActor::eventDestroyed
__declspec(noinline) void AActor::eventDestroyed()
{
    if (IsProbing(NAME_Destroyed))
        ProcessEvent(FindFunctionChecked(NAME_Destroyed, 0), 0, 0);
}

struct AActor_eventLostChild_Parms {
    AActor *Other;
};

// AActor::eventLostChild
__declspec(noinline) void AActor::eventLostChild(AActor *Other)
{
    if (IsProbing(NAME_LostChild)) {
        AActor_eventLostChild_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_LostChild, 0), &Parms, 0);
    }
}

// template UBOOL TArray::FindItem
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
