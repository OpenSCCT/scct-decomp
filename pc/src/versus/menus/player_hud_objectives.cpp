// player_hud_objectives.cpp -- the time left on each objective being taken
#include "hud_page_actors.h"
#include "player_hud_classes.h"
#include "../math/min_max.h"

// UObject::IsA
inline UBOOL UObject::IsA(UClass *Base) const
{
    for (const UField *Field = Class; Field; Field = Field->SuperField)
        if (Field == Base)
            return 1;
    return 0;
}

// FString
inline FString::~FString()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// IsShown
static inline BYTE IsShown(const MgmArea *Area)
{
    return Area->Visible;
}

// MgmPlayerHud::UpdateObjectiveTimers
bool MgmPlayerHud::UpdateObjectiveTimers()
{
    ASObjective *Hacked[2];
    INT Count = 0;
    for (INT i = 0; i < Hud->ActorToDraw.Num(); i++) {
        AActor *Actor = Hud->ActorToDraw(i);
        if (Actor->IsA(&ASObjective::PrivateStaticClass)) {
            ASObjective *Objective = static_cast<ASObjective *>(Actor);
            if (Objective->MinTriggerTime != 0.0f && Count < 2)
                Hacked[Count++] = Objective;
        }
    }
    for (INT j = Count; j < 2; j++)
        if (IsShown(ObjectiveTimers[j]))
            ObjectiveTimers[j]->SetVisible(0, 1);
    if (Count <= 0)
        return false;
    for (INT k = 0; k < Min(2, Count); k++) {
        ObjectiveNames[k] = FString::Printf(
            L"0:%02u", Max(0, INT(Hacked[k]->MinTriggerTime - Controller->GameReplicationInfo->ElapsedTime)));
        ObjectiveTimes[k]->SetText(*ObjectiveNames[k]);
        if (!ObjectiveTimers[k]->Visible) {
            ObjectiveTimers[k]->SetVisible(1, 1);
            ObjectiveTimers[k]->SetTime(0, 1);
            ObjectiveTimers[k]->SetPlaying(1);
        } else if (!ObjectiveTimers[k]->GetFrame()) {
            ObjectiveTimers[k]->SetPlaying(1);
        }
    }
    return true;
}
