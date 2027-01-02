// interaction_lists.cpp -- which objects each player has in use, and the base behaviour of an
// interaction
#include "interaction_lists.h"
#include "coop_interact_object.h"
#include "../../actor/level_infos.h"
#include "../../engine/game_info_class.h"
#include "../../core/core_globals.h"
#include "../../engine/engine_clock.h"
#include "../../level/level.h"
#include "../../object/class.h"

// FPlayerInteractions::FPlayerInteractions: an empty entry of the list of players. The name is
// invented.
extern UBOOL GIsEditor;

// UGlobalInteractionManager::PostInteract: a player has ended an interaction. Everything he held is
// released. The name follows AEInteractObject::PostInteract, which calls it.
void UGlobalInteractionManager::PostInteract(
    UEInteractionManager *Manager, AEInteractObject *Object)
{
    for (FPlayerInteractions *Entry = Players; Entry; Entry = Entry->Next) {
        if (Entry->Player->IManager == Manager || Object->bExclusive) {
            for (INT i = 0; i < Entry->Used.Num(); i++) {
                if (Entry->Used(i) == Object) {
                    for (INT j = 0; j < Entry->Used.Num(); j++)
                        if (Entry->Used(j)->bLock)
                            Entry->Used(j)->bLock = 0;
                    Entry->Used.Reset();
                    break;
                }
            }
        }
    }
}

// UGlobalInteractionManager::Interact: a player starts to use an object. The name follows
// AEInteractObject::Interact, which calls it.
void UGlobalInteractionManager::Interact(UEInteractionManager *Manager, AEInteractObject *Object)
{
    if (Object->bExclusive) {
        for (FPlayerInteractions *Entry = Players; Entry; Entry = Entry->Next) {
            INT Index;
            if (Entry->Used.FindItem(Object, Index))
                return;
        }
    }
    for (FPlayerInteractions *Entry = Players; Entry; Entry = Entry->Next)
        if (Entry->Player->IManager == Manager && Object->bExclusive)
            Entry->Used.AddItem(Object);
}

// UGlobalInteractionManager::InitInteract: a player has chosen an object. An object for one user is
// locked, and an interaction for two players asks the partner. The name follows
// AEInteractObject::InitInteract, which calls it.
void UGlobalInteractionManager::InitInteract(
    UEInteractionManager *Manager, AEInteractObject *Object)
{
    if (Object->bLock)
        return;
    if (Object->bExclusive) {
        for (FPlayerInteractions *Entry = Players; Entry; Entry = Entry->Next) {
            INT Index;
            if (Entry->Used.FindItem(Object, Index))
                return;
        }
        Object->bLock = 1;
    }

    APlayerController *Me = 0;
    APlayerController *Partner = 0;
    for (FPlayerInteractions *Entry = Players; Entry; Entry = Entry->Next) {
        if (Entry->Player->IManager == Manager) {
            if (Entry->Used.Num()) {
                if (Object->bSlave) {
                    Entry->Used.AddItem(Object);
                } else {
                    Entry->Used(0)->bLock = 0;
                    Entry->Used.Reset();
                }
            } else if (Object->bExclusive) {
                Entry->Used.AddItem(Object);
            }
            Me = Entry->Player;
        } else {
            Partner = Entry->Player;
        }
    }

    if (Object->IsA(AECoopInteractObject::StaticClass()) && Me && Partner) {
        AECoopInteractObject *Coop = (AECoopInteractObject *)Object;
        switch (Object->InteractionID) {
        case 1:
            Me->shareInteraction->eventSetup(1, Partner);
            Partner->Interaction = Partner->shareInteraction;
            Partner->shareInteraction->eventSetup(0, Me);
            break;
        case 2:
            Me->reviveInteraction->eventSetup(1, Partner);
            Partner->Interaction = Partner->reviveInteraction;
            Partner->reviveInteraction->eventSetup(0, Me);
            break;
        case 5:
            if (Partner->Interaction
                && Partner->Interaction->InteractionID == Object->InteractionID)
                Coop->eventSetup(0, Partner);
            break;
        case 7:
            {
                ULevel *ThisLevel = Me->GetLevel();
                if (ThisLevel->Engine->IsOnline())
                    ThisLevel->GetLevelInfo()->HeadsetPresent();
            }
            if (Timed.InteractionID != Object->InteractionID) {
                Timed.InteractionID = Object->InteractionID;
                Timed.Object = Object;
                Timed.StartTime = EngineSeconds();
                Coop->eventSetup(1, Partner);
            } else if (Timed.Object != Object) {
                if (EngineSeconds() - Timed.StartTime > 2.0) {
                    Coop->eventSetup(1, Partner);
                    Timed.Object->eventFailedCoopTimedInteraction();
                    Object->eventFailedCoopTimedInteraction();
                } else {
                    Object->InteractionPlayerController = Me;
                    Timed.Object->InteractionPlayerController = Partner;
                    UBOOL bMine = Coop->IsValidCoopInteraction();
                    UBOOL bPartners
                        = ((AECoopInteractObject *)Timed.Object)->IsValidCoopInteraction();
                    if (!bMine && !bPartners) {
                        Coop->eventSetup(1, Partner);
                        Timed.Object->eventFailedCoopTimedInteraction();
                        Object->eventFailedCoopTimedInteraction();
                    } else {
                        Coop->eventSetup(0, Partner);
                    }
                }
                appMemset(&Timed, 0, sizeof(Timed));
            } else {
                Timed.StartTime = EngineSeconds();
            }
            break;
        }
    }
}

// UGlobalInteractionManager::AddPlayer: gives a player an entry of the list. The name is invented.
void UGlobalInteractionManager::AddPlayer(APlayerController *Player)
{
    FPlayerInteractions *Entry;
    for (Entry = Players; Entry; Entry = Entry->Next)
        if (Entry->Player == Player)
            return;

    FPlayerInteractions *NewEntry = new FPlayerInteractions;
    NewEntry->Player = Player;
    if (!Players) {
        Players = NewEntry;
    } else {
        for (Entry = Players; Entry; Entry = Entry->Next) {
            if (!Entry->Next) {
                NewEntry->Previous = Entry;
                Entry->Next = NewEntry;
                break;
            }
        }
    }
    PlayerCount++;
}

// UGlobalInteractionManager::RemovePlayer: takes a player off the list. The name is invented.
void UGlobalInteractionManager::RemovePlayer(APlayerController *Player)
{
    for (FPlayerInteractions *Entry = Players; Entry; Entry = Entry->Next) {
        if (Entry->Player == Player) {
            if (Entry->Previous)
                Entry->Previous->Next = 0;
            delete Entry;
        }
    }
    PlayerCount--;
}

// UGlobalInteractionManager::Destroy: frees the list of players.
void UGlobalInteractionManager::Destroy()
{
    for (FPlayerInteractions *Entry = Players; Entry; Entry = Players) {
        Players = Entry->Next;
        delete Entry;
    }
    UObject::Destroy();
}

// UEInteractionManager::UEInteractionManager: nothing is selected, and the owner is the player.
INT CompareInteractions(AEInteractObject *Listed, AEInteractObject *New);

UEInteractionManager::UEInteractionManager()
    : SelectedInteractions(-1), m_PC((APlayerController *)GetOuter())
{
}

// UEInteractionManager::removeInteractionObj: takes an object off the list of what is in reach.
void UEInteractionManager::removeInteractionObj(AEInteractObject *Object)
{
    for (INT i = 0; i < Interactions.Num(); i++) {
        AEInteractObject *Current = Interactions(i);
        if (Current == Object) {
            if (m_PC)
                m_PC->VirtualSlot185((INT)Current, 0);
            Interactions.Remove(i);
            if (m_PC)
                m_PC->VirtualSlot184(3, 0, 0);
            break;
        }
    }
    if (SelectedInteractions == Interactions.Num())
        SelectedInteractions = Interactions.Num() - 1;
}

// What CompareInteractions answers. The names are invented.
enum EInteractionOrder {
    IO_Same,
    IO_Before,
    IO_Replace,
    IO_After
};

// UEInteractionManager::addInteractObj: puts an object in the list of what is in reach, by its
// priority. The list holds five.
void UEInteractionManager::addInteractObj(AEInteractObject *Object)
{
    for (INT i = 0; i < Interactions.Num(); i++) {
        AEInteractObject *Current = Interactions(i);
        switch (CompareInteractions(Current, Object)) {
        case IO_Same:
            return;
        case IO_Replace:
            Interactions(i) = Object;
            if (m_PC)
                m_PC->VirtualSlot184(3, 0, 0);
            return;
        case IO_Before:
            if (Interactions.Num() < 5) {
                Interactions.Insert(i);
                Interactions(i) = Object;
                if (m_PC)
                    m_PC->VirtualSlot184(3, 0, 0);
            }
            return;
        }
    }
    if (Interactions.Num() < 5) {
        Interactions.AddItem(Object);
        if (m_PC) {
            m_PC->VirtualSlot185((INT)Object, 1);
            m_PC->VirtualSlot184(3, 0, 0);
        }
    }
}

// AEInteractObject::ShouldBeTraceBy: a player finds the object by its usual primitive where the
// trace looks for interactions.
UPrimitive *AEInteractObject::ShouldBeTraceBy(
    AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit)
{
    if ((TraceFlags & 0x800) && SourceActor
        && (SourceActor->bIsPlayerPawn || (SourceActor->bIsNPCPawn && SourceActor->ColFlagNPC > 1)))
        return GetPrimitive();
    return 0;
}

// AEInteractObject::IsAvailable: whether nothing stands between the player and the object, seen
// from his middle or from his eyes.
UBOOL AEInteractObject::IsAvailable()
{
    FVector HitLocation, HitNormal;
    AActor *Hit = TraceCheck(HitLocation, HitNormal,
                             InteractionPlayerController->Pawn->Location, Location,
                             GDefaultVector, 0, ETT_AsProj, 1);
    if (Hit && Hit != InteractionPlayerController->Pawn) {
        FLOAT Height = InteractionPlayerController->Pawn->CollisionHeight * 0.7f;
        Hit = TraceCheck(HitLocation, HitNormal,
                         InteractionPlayerController->Pawn->ToWorld(FVector(0, 0, 1) * Height),
                         Location,
                         GDefaultVector, 0, ETT_AsProj, 1);
        if (Hit && Hit != InteractionPlayerController->Pawn)
            return 0;
    }
    return 1;
}

// AEInteractObject::PostBeginPlay: the object takes the size of its owner, a little larger, and
// moves with him.
void AEInteractObject::PostBeginPlay()
{
    AActor::PostBeginPlay();
    if (Owner) {
        if (CollisionRadius == ((AActor *)GetClass()->GetDefaultObject())->CollisionRadius
            && CollisionHeight == ((AActor *)GetClass()->GetDefaultObject())->CollisionHeight)
            SetCollisionSize(Owner->CollisionRadius + 50.0f, Owner->CollisionHeight + 50.0f, 0);
        SetBase(Owner);
    }
}

// AEInteractObject::PostScriptDestroyed: takes the object off the lists of all players.
void AEInteractObject::PostScriptDestroyed()
{
    AActor::PostScriptDestroyed();
    if (!GIsEditor) {
        for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++)
            if (Level->Game->pPlayerList(i) && Level->Game->pPlayerList(i)->IManager)
                Level->Game->pPlayerList(i)->IManager->removeInteractionObj(this);
    }
}

// AEInteractObject::AddAction: adds a line to what a player can do with the object. Without a
// number of its own the action gets its place in the list.
void AEInteractObject::AddAction(
    TArray<FstInteractionInfo> &actions, const FString &str, const BYTE &byte) const
{
    FstInteractionInfo &Action = actions(actions.AddZeroed());
    Action.actionDesc = str;
    Action.actionByte = byte != 255 ? byte : actions.Num() - 1;
}

// AEInteractObject::GetDescription: the script names the action. An empty text gives a line.
void AEInteractObject::GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc)
{
    FString Description = eventGetDescription();
    if (Description.Len() == 0)
        AddAction(actions, L"-----------");
    else
        AddAction(actions, Description);
}

// AEInteractObject::InitInteract: tells the script and, for an action that the mask allows, the
// manager of all players.
void AEInteractObject::InitInteract(AController *instigator, BYTE actionIdx)
{
    eventInitInteract(instigator);
    APlayerController *Player = (APlayerController *)instigator;
    if (Player->bIsPlayer && Player->IManager && Player->IManager->GIM) {
        if (actionIdx > 7 || ((1 << actionIdx) & ExclusiveMask))
            Player->IManager->GIM->InitInteract(Player->IManager, this);
    }
}

// AEInteractObject::Interact: a player starts to use the object.
void AEInteractObject::Interact(AController *instigator)
{
    APlayerController *Player = (APlayerController *)instigator;
    if (Player->bIsPlayer && Player->IManager && Player->IManager->GIM)
        Player->IManager->GIM->Interact(Player->IManager, this);
}

// AEInteractObject::PostInteract: a player has ended the interaction.
void AEInteractObject::PostInteract(AController *instigator)
{
    APlayerController *Player = (APlayerController *)instigator;
    if (Player->bIsPlayer && Player->IManager && Player->IManager->GIM)
        Player->IManager->GIM->PostInteract(Player->IManager, this);
}

// UEInteractionManager::InternalConstructor: constructs an interaction manager over a copy of its
// defaults. The class registration passes its address. The name is invented.
void ConstructEInteractionManager(void *Place)
{
    new(Place) UEInteractionManager;
}
