// gameplay_object_life.cpp -- AEGameplayObject: how it is set up and how it goes away
// The names are those of the script class and of the virtual functions of AActor that these methods replace.

#include "../../level/level.h"
#include "../ai/ai_manager.h"
#include "../mission/echelon_level_info.h"
#include "../mission/hollywood_manager.h"
#include "../pawn/echelon_pawn.h"
#include "gameplay_object.h"

// VIEW: part of AEAIZone, to be joined with actor/volumes.h. The name is invented.
class AEAIZoneView {
public:
    void ForgetActor(AActor *Actor);  // 0x9aef0
};

// AEGameplayObject::SEC_GO_PBP (0x2eac50) -- puts the spot where a guard repairs the object into the level.
void AEGameplayObject::SEC_GO_PBP()
{
    if (RepairSRAClass)
        GetLevel()->SpawnActor(RepairSRAClass, NAME_None, Location, FRotator(0, 0, 0), 0, 0, 0, this);
}

// AEGameplayObject::AccSetup (0x2eafa0) -- hangs the object on a bone of a pawn. Only some kinds can still be hit.
void AEGameplayObject::AccSetup(AEPawn *pawn, const FstAccessoryInfo &info)
{
    if (info.AccMesh)
        SetStaticMesh(info.AccMesh);
    SetOwner(pawn);
    pawn->AttachToBone(this, info.AccTag, info.AccDummy);
    if (info.AccInfo != 2 && info.AccInfo != 3)
        SetCollision(0);
    else {
        ColFlagProj = 3;
        HeatOpacity += 0.3f;
    }
}

// AEGameplayObject::PostScriptDestroyed (0x2ed8a0) -- the zones, the events of the level and the guards forget the
// object.
void AEGameplayObject::PostScriptDestroyed()
{
    AActor::PostScriptDestroyed();
    INT i;
    for (i = 0; i < Level->EAIZones.Num(); i++)
        ((AEAIZoneView *)Level->EAIZones(i))->ForgetActor(this);
    for (i = 0; i < Level->DynamicEvents.Num(); i++) {
        FsDynamicEvent &Event = Level->DynamicEvents(i);
        for (INT j = 0; j < Event.AffectedActors.Num(); j++) {
            if (Event.AffectedActors(j).TheActor == this)
                Event.AffectedActors.Remove(j--);
        }
    }
    AEAIManager *Manager = ((AEchelonLevelInfo *)Level)->LevelAIManager;
    if (Manager && Manager->HollywoodManager)
        Manager->HollywoodManager->UnsubscribeProp(this);
}
