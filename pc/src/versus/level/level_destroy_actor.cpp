// level_destroy_actor.cpp -- ULevel::DestroyActor
#include "../collision/level_collision_layout.h"
#include "../object/object_destroy.h"

class UPlayer : public UObject {
};

class APlayerController : public AController {
public:
    BYTE     unk_controller[0x4a4 - sizeof(AController)];
    UPlayer *Player;
};

class UChannel : public UObject {
public:
    virtual void Init();
    virtual void SetClosingFlag();
    virtual void Close();
};

enum { ROLE_Authority = 4 };
enum EConnectionState { USOCK_Closed = 1 };

class UNetConnection : public UPlayer {
public:
    BYTE             unk_28[0x6c - 0x28];
    EConnectionState State;
    BYTE             unk_70[0xef0 - 0x70];
    UChannel        *Channels[(0x26fc - 0xef0) / sizeof(UChannel *)];
};

class UNetDriver : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void LowLevelDestroy();
    virtual void LowLevelGetNetworkNumber();
    virtual void InitConnect();
    virtual void InitListen();
    virtual void TickFlush();
    virtual void TickDispatch();
    virtual void NotifyActorDestroyed(AActor *Actor);
};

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
