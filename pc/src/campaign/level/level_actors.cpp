// level_actors.cpp -- ULevel: making and destroying the actors of a level
#include "../actor/lights.h"
#include "../actor/volumes.h"
#include "../core/mem_stack.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../netz/coop_messages.h"
#include "../object/class.h"
#include "../mesh/skeletal_mesh.h"
#include "../sound/audio_subsystem.h"
#include "level.h"
#include "level_actors.h"
#include "model.h"

// ULevel::SpawnBrush: a brush at the origin. The name is that of the Versus executable's function.
ABrush *ULevel::SpawnBrush()
{
    return (ABrush *)SpawnActor(ABrush::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0));
}

// ULevel::DestroyLight
//
// Takes a light out of the lists of lights that the actors and the surfaces keep, and destroys it. The name is
// invented.
void ULevel::DestroyLight(AActor *Light)
{
    if (Light->bIsLight) {
        for (INT i = 0; i < Actors.Num(); i++) {
            if (Actors(i)) {
                ALight **Lights = Actors(i)->GetPerPixelLightList();
                if (Lights) {
                    for (INT j = 0; j < 4; j++) {
                        if (Lights[j] && Cast<ALight>(Light) == Lights[j]) {
                            Lights[j] = 0;
                        }
                    }
                }
            }
        }
        for (INT i = 0; i < Model->Surfs.Num(); i++) {
            FBspSurf &Surf = Model->Surfs(i);
            for (INT j = 0; j < 4; j++) {
                if (Surf.Lights[j] && Cast<ALight>(Light) == Surf.Lights[j]) {
                    Surf.Lights[j] = 0;
                }
            }
        }
    }
    DestroyActor(Light);
}

// ULevel::DestroyActor
//
// Takes an actor out of the level. The game keeps its memory until the next clean-up; the editor frees it at once.
UBOOL ULevel::DestroyActor(AActor *ThisActor, UBOOL bNetForce)
{
    if (!GIsEditor) {
        if (ThisActor->bStatic || ThisActor->bNoDelete) {
            return 0;
        }
        if (ThisActor->bDeleteMe) {
            return 1;
        }
    }
    INT iActor = GetActorIndex(ThisActor);
    Actors.ModifyItem(iActor);
    ThisActor->Modify();
    ThisActor->bPendingDelete = 1;
    if (ThisActor->GetStateFrame() && ThisActor->GetStateFrame()->StateNode) {
        ThisActor->ProcessEvent(ThisActor->FindFunctionChecked(NAME_EndState), 0);
        if (ThisActor->bDeleteMe) {
            return 1;
        }
    }
    if (ThisActor->Base) {
        ThisActor->SetBase(0);
        if (ThisActor->bDeleteMe) {
            return 1;
        }
    }
    if (ThisActor->Attached.Num() > 0) {
        for (INT i = ThisActor->Attached.Num() - 1; i >= 0; i--) {
            if (ThisActor->Attached(i)) {
                ThisActor->Attached(i)->SetBase(0);
            }
        }
    }
    ThisActor->eventDestroyed();
    ThisActor->PostScriptDestroyed();
    if (ThisActor->bDeleteMe) {
        return 1;
    }
    INT Index = 0;
    for (INT i = 0; i < Actors.Num(); i++) {
        AActor *Other = Actors(i);
        if (Other) {
            if (Other->Owner == ThisActor) {
                Other->SetOwner(0);
                if (ThisActor->bDeleteMe) {
                    return 1;
                }
            }
            if (Other->Touching.FindItem(ThisActor, Index)) {
                ThisActor->EndTouch(Other, 1);
                if (ThisActor->bDeleteMe) {
                    return 1;
                }
            }
        }
    }
    if (ThisActor->Owner) {
        ThisActor->Owner->eventLostChild(ThisActor);
        if (ThisActor->bDeleteMe) {
            return 1;
        }
    }
    if (Hash && ThisActor->bUseCollision) {
        Hash->RemoveActor(ThisActor);
    }
    Actors(iActor) = 0;
    ThisActor->bDeleteMe = 1;
    ThisActor->RemoveFromLeaves();
    if (Engine->Audio) {
        Engine->Audio->VirtualSlot37(ThisActor, 1, 0, 0, 0);
    }
    ThisActor->ConditionalDestroy();
    if (!GIsEditor) {
        ThisActor->Deleted = FirstDeleted;
        FirstDeleted = ThisActor;
    } else {
        CleanupDestroyed(1);
    }
    return 1;
}

// ULevel::CleanupDestroyed
//
// Gives up the references to the destroyed actors and frees them, once there are 64 of them or bForce is set. In a
// co-op session the host tells the other game to do the same.
void ULevel::CleanupDestroyed(UBOOL bForce)
{
    if (!GIsEditor && !bForce) {
        CompactActors();
    }
    if (!FirstDeleted) {
        return;
    }
    INT NumDeleted = 0;
    for (AActor *Actor = FirstDeleted; Actor; Actor = Actor->Deleted) {
        NumDeleted++;
    }
    if (NumDeleted < 64 && !bForce) {
        return;
    }
    if (Engine->bMultiplayer && Engine->bOnline && IsCoopSessionRunning()) {
        if (!bForce) {
            if (Engine->netRole == 1 && !GCleanupRequested) {
                SendCoopMessage(10, 0);
                GCleanupRequested = 1;
            }
            return;
        }
        GCleanupRequested = 0;
    }
    for (INT i = 0; i < Actors.Num(); i++) {
        if (Actors(i)) {
            Actors(i)->GetClass()->CleanupDestroyed((BYTE *)Actors(i));
        }
    }
    INT NumObjects = 0;
    for (INT i = 0; i < GetLevelInfo()->AIObj.Num(); i++) {
        if (GetLevelInfo()->AIObj(i)) {
            NumObjects++;
            GetLevelInfo()->AIObj(i)->GetClass()->CleanupDestroyed((BYTE *)GetLevelInfo()->AIObj(i));
        }
    }
    if (NumObjects > 50) {
        TArray<UObject *> Objects;
        for (INT i = 0; i < GetLevelInfo()->AIObj.Num(); i++) {
            UObject *Object = GetLevelInfo()->AIObj(i);
            if (Object) {
                Objects.AddItem(Object);
            }
        }
        GetLevelInfo()->AIObj.ArrayNum = 0;
        for (INT i = 0; i < Objects.Num(); i++) {
            GetLevelInfo()->AIObj.AddItem(Objects(i));
        }
    }
    if (!GIsEditor) {
        while (FirstDeleted) {
            AActor *Actor = FirstDeleted;
            FirstDeleted = Actor->Deleted;
            if (Actor->MeshInstance) {
                delete Actor->MeshInstance;
                Actor->MeshInstance = 0;
            }
            delete Actor;
        }
    }
}

// ULevel::SpawnActor
//
// Makes an actor of a class, unless its class forbids that or it does not fit where it is wanted.
AActor *ULevel::SpawnActor(UClass *Class, FName InName, FVector Location, FRotator Rotation, AActor *Template,
                           UBOOL bNoCollisionFail, UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator)
{
    if (!Class) {
        return 0;
    }
    if (Class->ClassFlags & CLASS_Abstract) {
        return 0;
    }
    if (!Class->IsChildOf(AActor::StaticClass())) {
        return 0;
    }
    if (!GIsEditor
        && (((AActor *)Class->GetDefaultObject())->bStatic || ((AActor *)Class->GetDefaultObject())->bNoDelete)) {
        return 0;
    }
    if (!Template) {
        Template = (AActor *)Class->GetDefaultObject();
    }
    if ((Template->bCollides || Template->bCollideWhenPlacing) && !bNoCollisionFail) {
        DWORD TraceFlags = 4;
        if (Template->bIsPlayerPawn) {
            TraceFlags = 0x8004;
        } else if (Template->bIsNPCPawn) {
            TraceFlags = 0x10004;
        } else if (Template->bIsProjectile) {
            TraceFlags = 0x20004;
        }
        if (!FindSpot(0, Template->GetCylinderExtent(), Location, TraceFlags)) {
            return 0;
        }
    }
    INT iActor = Actors.Add();
    AActor *Actor = Actors(iActor) = (AActor *)UObject::StaticConstructObject(Class, GetOuter(), InName, 0, Template);
    Actor->SetFlags(RF_Transactional);
    Actor->Tag = Class->GetFName();
    Actor->Region = FPointRegion(GetLevelInfo(), INDEX_NONE, 0);
    Actor->Level = GetLevelInfo();
    Actor->bTicked = !Ticked;
    Actor->XLevel = this;
    if (Actor->Brush) {
        Actor->Brush = 0;
    }
    Actor->Location = Location;
    Actor->Rotation = Rotation;
    if (Actor->bUseCollision && Hash) {
        Hash->AddActor(Actor);
    }
    Actor->Region = FPointRegion(GetLevelInfo(), INDEX_NONE, 0);
    Actor->PhysicsVolume = GetLevelInfo()->PhysicsVolume;
    Actor->SetOwner(Owner);
    Actor->Instigator = Instigator;
    Actor->InitExecution();
    Actor->Spawned();
    Actor->eventPreBeginPlay();
    if (!GIsEditor) {
        Actor->PreBeginPlay();
    }
    Actor->eventBeginPlay();
    if (Actor->bDeleteMe) {
        return 0;
    }
    Actor->SetZone(iActor == 0, 1);
    Actor->ClearRenderData();
    if (!bNoCollisionFail) {
        if (Actor->bUseCollision && Hash) {
            Hash->RemoveActor(Actor);
        }
        if (CheckEncroachment(Actor, Actor->Location, Actor->Rotation, 1)) {
            DestroyActor(Actor);
            return 0;
        }
        if (Actor->bUseCollision && Hash) {
            Hash->AddActor(Actor);
        }
    }
    Actor->eventPostBeginPlay();
    if (!GIsEditor) {
        Actor->PostBeginPlay();
    }
    Actor->eventSetInitialState();
    if (GIsEditor) {
        Actor->SetScriptDefaults();
    }
    if (!Actor->Base && Actor->bCollides && Actor->bIsPawn
        && (Actor->Physics == PHYS_None || Actor->Physics == PHYS_Rotating)) {
        Actor->FindBase();
    }
    if (InTick) {
        NewlySpawned = new (GEngineMem) FActorLink(Actor, NewlySpawned);
    }
    return Actor;
}

// ULevel::CompactActors
//
// Closes the gaps that destroyed actors left in the list of dynamic actors. The name is that of the Versus function.
void ULevel::CompactActors()
{
    INT NewIndex = iFirstDynamicActor;
    for (INT i = iFirstDynamicActor; i < Actors.Num(); i++) {
        if (Actors(i) && !Actors(i)->bDeleteMe) {
            if (NewIndex != i) {
                Actors.ModifyItem(NewIndex);
            }
            Actors(NewIndex) = Actors(i);
            NewIndex++;
        }
    }
    if (NewIndex != Actors.Num()) {
        Actors.Remove(NewIndex, Actors.Num() - NewIndex);
    }
}
