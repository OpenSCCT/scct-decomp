// versus_gameservice_groups.cpp -- sending groups of numbers about a match to the service
#include "versus_gameservice_match.h"
#include "versus_core_name_table.h"

// One number of a group.
struct FUbiGroupItem {
    INT unk_0;
    INT Value;
};
void __cdecl OnGroupAnswer();
extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }

enum {
    GROUP_Ladder   = 1,
    GROUP_Session  = 2,
    GROUP_Objectives = 3,
    GROUP_Empty    = 4
};
enum { REQUEST_Match = 3 };              // FGameServiceRequest::Type

// UGameServiceSubsystem::SendGroup: asks the service to store a group of numbers and returns the
// request's number, or 0 if it failed.
// guess: the array nothing uses. Retail checks this function's frame for a buffer overrun, which
// the compiler does only for a function that declares an array; its size and type leave no trace.
INT UGameServiceSubsystem::SendGroup(const INT *Values, INT Count, INT Kind)
{
    ANSICHAR Text[0x20];
    INT Id;
    FUbiGroupItem *Items;
    if (Values && Count)
        Items = (FUbiGroupItem *)GMalloc->Malloc(Count * sizeof(FUbiGroupItem), L"new");
    else
        Items = 0;
    for (INT i = 0; i < Count; i++) {
        Items[i].Value = Values[i];
        Items[i].unk_0 = 0;
    }
    Id = 0;
    if (Client->UnkFunc_10b3cdd0(Kind, Items, Count, &OnGroupAnswer, this, &Id) < 0)
        Id = 0;
    if (Items)
        GMalloc->Free(Items);
    return Id;
}

// UGameServiceSubsystem::GetSpyGadgets: the gadgets the spies may use.
INT UGameServiceSubsystem::GetSpyGadgets()
{
    return GameInfo->Teams[0]->bDisallowedInv << 5 | GameInfo->Gadgets & 0x1f;
}

// UGameServiceSubsystem::GetMercGadgets: the gadgets the mercenaries may use.
INT UGameServiceSubsystem::GetMercGadgets()
{
    DWORD Gadgets = GameInfo->Gadgets;
    return ((Gadgets >> 2 & 0x60 | Gadgets & 0x1e00) >> 2 | Gadgets & 0x60) >> 3
           | GameInfo->Teams[1]->bDisallowedInv << 8;
}

// UGameServiceSubsystem::SendSession
void UGameServiceSubsystem::SendSession()
{
    if (GameInfo && GameInfo->sessionId) {
        TArray<INT> Data;
        Data.Empty(1);
        Data.AddItem(GameInfo->sessionId);
        INT Id = SendGroup(&Data(0), Data.Num(), GROUP_Session);
        if (Id)
            Client->AddGroupRequest(Id, GROUP_Session, Data);
    }
}

// UGameServiceSubsystem::AddObjectiveStats: three numbers for each part of the objective the
// players got anywhere with: its number, how much of it they did and when.
void UGameServiceSubsystem::AddObjectiveStats(ASObjective *Objective, TArray<INT> *Data)
{
    if (Objective->activated) {
        for (INT i = 0; i < Objective->Triggers.Num(); i++) {
            ASObjectiveTrigger *Trigger = Objective->Triggers(i);
            // The number at the end of the object's name, which starts with the class's.
            const TCHAR *ClassName = FName::Names(Trigger->Class->Name.Index)->Name;
            const TCHAR *Name = FName::Names(Trigger->Name.Index)->Name;
            INT Number = appAtoi(Name + appStrlen(ClassName));
            INT Percent;
            if (Trigger->IsA(&ASFlag::PrivateStaticClass)) {
                ASFlag *Flag = (ASFlag *)Trigger;
                if (Flag->complete)
                    Percent = Flag->finalDropZone + 100;
                else if (Flag->FlagCarrier)
                    Percent = 50;
                else
                    Percent = 0;
            } else {
                if (Trigger->complete)
                    Percent = 100;
                else
                    Percent = Trigger->VirtualSlot79();
            }
            if (Percent) {
                Data->AddItem(Number);
                Data->AddItem(Percent);
                Data->AddItem(Trigger->takenTime);
            }
        }
    }
}

// UGameServiceSubsystem::SendObjectives
void UGameServiceSubsystem::SendObjectives()
{
    if (GameInfo->GameMode == GM_Multi) {
        FGameServiceClient *Service = Client;
        INT i;
        for (i = Service->Requests.Num() - 1; i >= 0; i--)
            if (Service->Requests(i).Type == REQUEST_Match)
                break;
        if (i >= 0) {
            INT Match = Service->Requests(i).unk_8;
            TArray<INT> Data;
            Data.Empty(32);
            Data.AddItem(Match);
            ULevel *Level = unk_3923c0->unk_130;
            INT Count = Level->unk_cc.Num();
            for (INT j = 0; j < Count; j++) {
                AActor *Actor = Level->unk_cc(j);
                if (!Actor->IsA(&ASMission::PrivateStaticClass))
                    AddObjectiveStats((ASObjective *)Actor, &Data);
            }
            if (Data.Num() > 1) {
                INT Id = SendGroup(&Data(0), Data.Num(), GROUP_Objectives);
                if (Id)
                    Client->AddGroupRequest(Id, GROUP_Objectives, Data);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
INT Driver_Groups(UGameServiceSubsystem *Service, const INT *Values, INT Count)
{
    INT Id = Service->SendGroup(Values, Count, GROUP_Ladder);
    Service->SendSession();
    Service->SendObjectives();
    Id += Service->GetSpyGadgets();
    return Id + Service->GetMercGadgets();
}
