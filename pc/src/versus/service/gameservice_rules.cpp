// gameservice_rules.cpp -- telling the service the rules of the match that starts
#include "gameservice_match.h"
#include "../actor/replication_info.h"
#include "../game/mission/sbase_game_info.h"

enum { GROUP_Rules = 1 };

// FAKEMATCH: the original is a plain TArray<INT>. The compiler expanded FArray::Add and the
// destructor in place in this function, except in the first AddItem; the same class in smaller
// functions keeps every call. These two classes name which calls are expanded.
class FExpandedArray : public FArray {
public:
    __forceinline INT AddExpanded(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
};
class FExpandedNumbers : public FExpandedArray {
public:
    ~FExpandedNumbers() { Remove(0, ArrayNum, sizeof(INT)); }
    INT Num() const { return ArrayNum; }
    INT &operator()(INT Index) { return ((INT *)Data)[Index]; }
    INT AddFirstItem(const INT &Item)
    {
        INT Index = Add(1, sizeof(INT));
        (*this)(Index) = Item;
        return Index;
    }
    __forceinline INT AddItem(const INT &Item)
    {
        INT Index = AddExpanded(1, sizeof(INT));
        (*this)(Index) = Item;
        return Index;
    }
    operator const TArray<INT> &() const { return *(const TArray<INT> *)(const FArray *)this; }
};

// UGameServiceSubsystem::SendLadderStats: sends the rules of the match and the teams' gadgets.
void UGameServiceSubsystem::SendLadderStats()
{
    FExpandedNumbers Data;
    Data.FArray::Empty(sizeof(INT), 32);
    Data.AddFirstItem(GameInfo->GameMode - GM_DiskHunt);
    INT Players = 0;
    for (INT i = 0; i < GameInfo->PRIArray.Num(); i++)
        if (!GameInfo->PRIArray(i)->bOnlySpectator)
            Players++;
    Data.AddItem(Players);
    Data.AddItem(GameInfo->TeamLivesATT);
    Data.AddItem(GameInfo->TeamLivesDEF);
    Data.AddItem(GameInfo->TimesRespawn);
    if (GameInfo->GameMode == GM_DiskHunt) {
        Data.AddItem(GameInfo->NumDisks);
        Data.AddItem(GameInfo->NumDisksToWin);
    } else {
        Data.AddItem(0);
        Data.AddItem(0);
    }
    Data.AddItem(GameInfo->TimeLimit);
    Data.AddItem(GameInfo->GamesInARow);
    ALevelInfo *Info = unk_3923c0->Level->GetLevelInfo();
    INT Flags = GameInfo->Revenge | GameInfo->allowVoiceChat << 1 | GameInfo->bRandomMap << 2
                | GameInfo->GameWithRanking << 3 | GameInfo->bAlternateMode << 4
                | Client->MatchInfo.bTutorMode << 5
                | (Info->NetMode == NM_DedicatedServer ? 0x40 : 0);
    Data.AddItem(Flags);
    Data.AddItem(Client->Standings[0].Level);
    Data.AddItem(Client->MatchInfo.LevelRange);
    Data.AddItem(GetSpyGadgets());
    ASTeamInfo *Spies = (ASTeamInfo *)GameInfo->Teams[0];
    Data.AddItem(Spies->iNBGadgets);
    Data.AddItem(GetMercGadgets());
    ASTeamInfo *Mercs = (ASTeamInfo *)GameInfo->Teams[1];
    Data.AddItem(Mercs->iNBGadgets);
    INT Id = SendGroup(&Data(0), Data.Num(), GROUP_Rules);
    if (Id) {
        SessionQuery = Id;
        Client->AddGroupRequest(Id, GROUP_Rules, Data);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Rules(UGameServiceSubsystem *Service)
{
    Service->SendLadderStats();
    Service[1].SendLadderStats();
}
