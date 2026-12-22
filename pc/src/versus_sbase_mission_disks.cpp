// versus_sbase_mission_disks.cpp -- how a mission picks the disks that are in play
#include "versus_sbase_mission_types.h"

// Set while script functions may be looked up. Descriptive name.
extern UBOOL GScriptFunctionLookupEnabled;

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

inline UObject *UObject::FindInStateOrClass(FName InName, INT Global)
{
    if (StateFrame && StateFrame->StateNode && !Global) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash,
                                         InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    if (Found && (Found->GetClass()->ClassCastFlags & CLASS_IsAUFunction))
        return (UFunction *)Found;
    return 0;
}

inline UFunction *UObject::FindFunctionChecked(FName InName, INT Global)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    return CastFunction(FindInStateOrClass(InName, Global));
}

extern "C" __declspec(dllimport) int __cdecl rand(void);

inline INT appRand() { return rand(); }

// SBase.SDisk: 0x408 bytes
class ASDisk : public ASObjectiveTrigger {
public:
    INT ResetTime;
    BYTE Group;
    FVector InitialLocation;
    FRotator InitialRotation;
};

inline void ASObjectiveTrigger::eventDoReset()
{
    ProcessEvent(FindFunctionChecked(NAME_DoReset, 0), 0, 0);
}

enum { MAX_DISK_GROUPS = 10 };          // name invented

// ASMission::execActivateDisks: activates a number of the disks of the mission, taking a random
// one of each group in turn.
void ASMission::execActivateDisks(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Number);
    P_FINISH;

    INT Groups[MAX_DISK_GROUPS];
    INT i;
    INT DiskCount = 0;
    for (i = 0; i < MAX_DISK_GROUPS; i++)
        Groups[i] = -1;
    for (i = 0; i < Triggers.Num(); i++) {
        ASDisk *Disk = (ASDisk *)Triggers(i);
        if (Disk) {
            for (INT j = 0; j < MAX_DISK_GROUPS; j++) {
                if (Groups[j] == Disk->Group)
                    break;
                if (Groups[j] == -1) {
                    Groups[j] = Disk->Group;
                    break;
                }
            }
            DiskCount++;
            Disk->bActive = 0;
        }
    }
    if (Number > DiskCount)
        Number = DiskCount;

    INT Activated = 0;
    INT GroupIndex = 0;
    while (Activated < Number) {
        INT Inactive = 0;
        for (i = 0; i < Triggers.Num(); i++) {
            ASDisk *Disk = (ASDisk *)Triggers(i);
            if (Disk && !Disk->bActive && Disk->Group == Groups[GroupIndex])
                Inactive++;
        }
        INT Chosen = 0;
        if (Inactive)
            Chosen = appRand() % Inactive;
        INT Matching = 0;
        for (i = 0; i < Triggers.Num(); i++) {
            ASDisk *Disk = (ASDisk *)Triggers(i);
            if (Disk && !Disk->bActive && Disk->Group == Groups[GroupIndex]) {
                Matching++;
                if (Matching - 1 == Chosen) {
                    Triggers(i)->eventDoReset();
                    Activated++;
                    break;
                }
            }
        }
        GroupIndex++;
        if (Groups[GroupIndex] == -1)
            GroupIndex = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
void Driver_ActivateDisks()
{
    RegisterNative((Native)&ASMission::execActivateDisks);
}
