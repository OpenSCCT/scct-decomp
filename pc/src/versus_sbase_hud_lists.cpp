// versus_sbase_hud_lists.cpp -- the alarms, objectives and jammed devices the head-up display lists
#include "versus_sbase_hud_layout.h"

// ASHud::execAddAlarm: the first alarm of high priority starts the alarm sound.
void ASHud::execAddAlarm(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(ASAlarm, Alarm);
    P_FINISH;

    INT Index;
    if (AlarmsList.FindItem(Alarm, Index))
        return;
    UBOOL bFirst = 1;
    for (INT i = 0; i < AlarmsList.Num(); i++) {
        if (AlarmsList(i)->MessagePriority > 4) {
            bFirst = 0;
            break;
        }
    }
    INT Free = AlarmsList.FindItemIndex(0);
    if (Free != -1) {
        AlarmsList(Free) = Alarm;
    } else {
        AlarmsList.Insert(0, 1);
        AlarmsList(0) = Alarm;
    }
    if (bFirst && Alarm->MessagePriority > 4 && GetLevel()->Engine->Audio)
        GetLevel()->Engine->Audio->PlaySound(PlayerOwner, 0, Snd_HiPrioAlarm, PlayerOwner->Location,
                                             1.0f, 100.0f, 1.0f, 0x12, 0, 0, -1);
}

// ASHud::execRemoveAlarm: the last alarm of high priority to go stops the alarm sound.
void ASHud::execRemoveAlarm(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(ASAlarm, Alarm);
    P_FINISH;

    INT Index = AlarmsList.FindItemIndex(Alarm);
    if (Index != -1)
        AlarmsList.Remove(Index);
    INT i;
    for (i = 0; i < AlarmsList.Num(); i++)
        if (AlarmsList(i)->MessagePriority > 4)
            break;
    if (i == AlarmsList.Num() && GetLevel()->Engine->Audio)
        GetLevel()->Engine->Audio->StopSound(PlayerOwner, Snd_HiPrioAlarm);
}

// ASHud::execAddObjective
void ASHud::execAddObjective(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(ASObjectiveTrigger, Objective);
    P_FINISH;

    INT Index;
    if (ObjectivesList.FindItem(Objective, Index))
        return;
    INT Free = ObjectivesList.FindItemIndex(0);
    if (Free != -1) {
        ObjectivesList(Free) = Objective;
    } else {
        ObjectivesList.Insert(0, 1);
        ObjectivesList(0) = Objective;
    }
}

// ASHud::execAddMalfunctionGPO
void ASHud::execAddMalfunctionGPO(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(GPOLocation);
    P_FINISH;

    INT Index;
    if (!MalfunctionGamePlayObjects.FindItem(GPOLocation, Index)) {
        MalfunctionGamePlayObjects.Insert(0, 1);
        MalfunctionGamePlayObjects(0) = GPOLocation;
    }
}

// ASHud::execRemoveMalfunctionGPO
void ASHud::execRemoveMalfunctionGPO(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(GPOLocation);
    P_FINISH;

    INT Index = MalfunctionGamePlayObjects.FindItemIndex(GPOLocation);
    if (Index != -1)
        MalfunctionGamePlayObjects.Remove(Index);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_HudLists(Native *Natives)
{
    Escape(GNatives);
    Natives[0] = (Native)&ASHud::execAddAlarm;
    Natives[1] = (Native)&ASHud::execRemoveAlarm;
    Natives[2] = (Native)&ASHud::execAddObjective;
    Natives[3] = (Native)&ASHud::execAddMalfunctionGPO;
    Natives[4] = (Native)&ASHud::execRemoveMalfunctionGPO;
}
