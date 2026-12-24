// actor_touching.cpp -- what an actor touches, and the zones of the level it is listed in
#include "../engine/editor_globals.h"
#include "../level/level.h"
#include "../level/model.h"
#include "../mesh/skeletal_mesh.h"
#include "actor.h"

// TouchTo: lists Other among what an actor touches and tells the actor. Returns whether they still touch then. The name
// is that of the Versus function.
static UBOOL TouchTo(AActor *Actor, AActor *Other)
{
    INT i;
    for (i = 0; i < Actor->Touching.Num(); i++) {
        if (Actor->Touching(i) == Other) {
            return 1;
        }
    }
    Actor->Touching.AddItem(Other);
    Actor->eventTouch(Other);
    for (i = 0; i < Actor->Touching.Num(); i++) {
        if (Actor->Touching(i) == Other) {
            return 1;
        }
    }
    return 0;
}

// AActor::BeginTouch: tells both of two actors that they touch now. The name is that of the Versus function.
void AActor::BeginTouch(AActor *Other)
{
    if (TouchTo(this, Other)) {
        TouchTo(Other, this);
    }
}

// AActor::EndTouch: tells both of two actors that they touch no more. The name is that of the Versus function.
void AActor::EndTouch(AActor *Other, UBOOL bNoNotifySelf)
{
    INT Index = 0;
    if (!bNoNotifySelf && Touching.FindItem(Other, Index)) {
        eventUnTouch(Other);
    }
    Touching.RemoveItem(Other);
    if (Other->Touching.FindItem(this, Index)) {
        Other->eventUnTouch(this);
        Other->Touching.RemoveItem(this);
    }
}

// AActor::RemoveFromLeaves: takes the actor out of the lists of the zones it lies in. The name is invented.
void AActor::RemoveFromLeaves()
{
    if (!GIsEditor && (!bIsLight || !bRenderAtEndOfFrame) && GetLevel() && GetLevel()->Model && GetLevel()->Model->NumZones) {
        static TArray<INT> Zones;
        Zones.ArrayNum = 0;
        INT i;
        for (i = 0; i < Leaves.Num(); i++) {
            Zones.AddUniqueItem(GetLevel()->Model->Leaves(Leaves(i)).iZone);
        }
        for (i = 0; i < Zones.Num(); i++) {
            GetLevel()->Model->Zones[Zones(i)].Actors.RemoveItem(this);
        }
        GetLevel()->Model->Zones[0].Actors.RemoveItem(this);
    }
}

// AActor::UpdateLeafZones: puts the actor on the lists of the zones it lies in now, and takes it off those it has left.
// The name is invented.
void AActor::UpdateLeafZones(const TArray<INT> &OldZones)
{
    static TArray<INT> Zones;
    if (bIsLight && bRenderAtEndOfFrame) {
        return;
    }
    Zones.ArrayNum = 0;
    INT i;
    for (i = 0; i < Leaves.Num(); i++) {
        Zones.AddUniqueItem(GetLevel()->Model->Leaves(Leaves(i)).iZone);
    }
    for (i = 0; i < OldZones.Num(); i++) {
        if (Zones.FindItemIndex(OldZones(i)) == INDEX_NONE) {
            GetLevel()->Model->Zones[OldZones(i)].Actors.RemoveItem(this);
        }
    }
    for (i = 0; i < Zones.Num(); i++) {
        if (OldZones.FindItemIndex(Zones(i)) == INDEX_NONE) {
            GetLevel()->Model->Zones[Zones(i)].Actors.AddUniqueItem(this);
        }
    }
    if (bRenderAtEndOfFrame) {
        GetLevel()->Model->Zones[0].Actors.AddUniqueItem(this);
    }
}
