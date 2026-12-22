// versus_sbase_hud_objectives_list.cpp -- ASHud::execBuildObjectivesAndTriggersList
#include "versus_sbase_hud_drawing_layout.h"

// UObject::IsA (0x92b40), a header function: expanded here except at the innermost test
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// ASHud::execBuildObjectivesAndTriggersList: lists every actor the display marks, each with the
// place of its icon in the icon texture. A new entry starts out invisible.
void ASHud::execBuildObjectivesAndTriggersList(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    ObjectivesAndTriggersList.Empty();
    ULevel *Level = GetLevel();
    for (INT i = 0; i < Level->Actors.Num(); i++) {
        if (!Level->Actors(i))
            continue;
        if (Level->Actors(i)->IsA(ASDisk::StaticClass())) {
            INT Index = ObjectivesAndTriggersList.Add();
            ObjectivesAndTriggersList(Index).objactor = Level->Actors(i);
            ObjectivesAndTriggersList(Index).objvisibility = 0;
            ObjectivesAndTriggersList(Index).objtargetvisibility = 0;
            ObjectivesAndTriggersList(Index).iconx = 224;
            ObjectivesAndTriggersList(Index).icony = 96;
        } else if (Level->Actors(i)->IsA(ASObjective::StaticClass())
                   && !Level->Actors(i)->IsA(ASMission::StaticClass())) {
            INT Index = ObjectivesAndTriggersList.Add();
            ObjectivesAndTriggersList(Index).objactor = Level->Actors(i);
            ObjectivesAndTriggersList(Index).objvisibility = 0;
            ObjectivesAndTriggersList(Index).objtargetvisibility = 0;
            for (INT j = 0; j < ((ASObjective *)Level->Actors(i))->Triggers.Num(); j++) {
                if (((ASObjective *)Level->Actors(i))->Triggers(j)) {
                    INT Trigger = ObjectivesAndTriggersList.Add();
                    ObjectivesAndTriggersList(Trigger).objactor =
                        ((ASObjective *)Level->Actors(i))->Triggers(j);
                    ObjectivesAndTriggersList(Trigger).objvisibility = 0;
                    ObjectivesAndTriggersList(Trigger).objtargetvisibility = 0;
                    if (((ASObjective *)Level->Actors(i))->Triggers(j)->IsA(
                                   ASComputerObjectiveTrigger::StaticClass())) {
                        ObjectivesAndTriggersList(Index).iconx = 64;
                        ObjectivesAndTriggersList(Index).icony = 96;
                        ObjectivesAndTriggersList(Trigger).iconx = 64;
                        ObjectivesAndTriggersList(Trigger).icony = 96;
                    } else if (((ASObjective *)Level->Actors(i))->Triggers(j)->IsA(
                                   ASFlag::StaticClass())) {
                        ObjectivesAndTriggersList(Index).iconx = 0;
                        ObjectivesAndTriggersList(Index).icony = 96;
                        ObjectivesAndTriggersList(Trigger).iconx = 0;
                        ObjectivesAndTriggersList(Trigger).icony = 96;
                    } else if (((ASObjective *)Level->Actors(i))->Triggers(j)->IsA(
                                   ASFlagDropZone::StaticClass())) {
                        ObjectivesAndTriggersList(Index).iconx = 128;
                        ObjectivesAndTriggersList(Index).icony = 96;
                        ObjectivesAndTriggersList(Trigger).iconx = 128;
                        ObjectivesAndTriggersList(Trigger).icony = 96;
                    } else if (((ASObjective *)Level->Actors(i))->Triggers(j)->IsA(
                                   ASBombTargetObjectiveTrigger::StaticClass())) {
                        ObjectivesAndTriggersList(Index).iconx = 32;
                        ObjectivesAndTriggersList(Index).icony = 96;
                        ObjectivesAndTriggersList(Trigger).iconx = 32;
                        ObjectivesAndTriggersList(Trigger).icony = 96;
                    }
                }
            }
        } else if (Level->Actors(i)->IsA(ASBasicGamePlayObject::StaticClass())
                       && ((ASBasicGamePlayObject *)Level->Actors(i))->bSecondaryObjective
                   || Level->Actors(i)->IsA(ASInterrupteur::StaticClass())
                       && ((ASInterrupteur *)Level->Actors(i))->bInitialSecondaryObjective) {
            INT Index = ObjectivesAndTriggersList.Add();
            ObjectivesAndTriggersList(Index).objactor = Level->Actors(i);
            ObjectivesAndTriggersList(Index).objvisibility = 0;
            ObjectivesAndTriggersList(Index).objtargetvisibility = 0;
            ObjectivesAndTriggersList(Index).iconx = 32;
            ObjectivesAndTriggersList(Index).icony = 64;
        } else if (Level->Actors(i)->IsA(ASFlagDropZone::StaticClass())) {
            INT Index = ObjectivesAndTriggersList.Add();
            ObjectivesAndTriggersList(Index).objactor = Level->Actors(i);
            ObjectivesAndTriggersList(Index).objvisibility = 0;
            ObjectivesAndTriggersList(Index).objtargetvisibility = 0;
            ObjectivesAndTriggersList(Index).iconx = 128;
            ObjectivesAndTriggersList(Index).icony = 96;
        }
    }
}
