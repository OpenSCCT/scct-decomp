// gameservice_match_query.cpp -- UGameServiceSubsystem::MatchQuery
//
// The parameters named after the script ones are those of SBase.SXBoxLiveRef.MatchQuery at the
// same place; the names of the others are ours, after what the retail code tests with them.

#include "gameservice.h"

#define ANY (-1)
#define PLAYER_TIME_RANGE 3600      // guess: seconds

// Destroys the elements and keeps the storage. A match has nothing to destroy.
template<> inline void ResetArray(TArray<FRoomInfo> &Array)
{
    for (INT i = 0; i < Array.ArrayNum; i++)
        Array(i).~FRoomInfo();
    Array.ArrayNum = 0;
}

// Compares the version a match was made with to another; name invented.
inline INT CompareVersion(const TCHAR *Version, const FRoomInfo *Match)
{
    const TCHAR *MatchVersion = Match->Game;
    return appStrcmp(MatchVersion, Version);
}

// UGameServiceSubsystem::GetLevelBracket: found matches are sorted by it. The function itself is
// recorded from service/gameservice_level_bracket.cpp; retail calls it here.
__declspec(noinline) inline INT UGameServiceSubsystem::GetLevelBracket(INT Level)
{
    if (Level < 150)
        return 0;
    return Level >= 999 ? 2 : 1;
}

// UGameServiceSubsystem::MatchQuery
INT UGameServiceSubsystem::MatchQuery(FString MapName, INT GameModes, INT LadderGame,
                                      INT LowerLevel, INT UpperLevel, INT PlayerLevel,
                                      INT LobbyIndex, FString ServerName, INT PunkBuster,
                                      INT bLocked, INT Ping, INT bAnyVersion, INT bFull,
                                      INT bCheckBlackList, INT Tutor, INT Alternate, INT PlayerTime)
{
    if (LobbyIndex == -1)
        return 0;
    ResetArray(Matches);
    if (LobbyIndex < Client->Lobbies->Num() && Client->Lobbies->Num() > 0) {
        FRoomList &List = (*Client->Lobbies)(LobbyIndex).Rooms;
        for (FRoomNode *Node = List.Begin(); Node != List.End(); Node = Node->Next) {
            if (GameModes != ANY && !(GameModes & (1 << (Node->GameMode - 4))))
                continue;
            if (!bFull && Node->NumPlayers == Node->MaxPlayers)
                continue;
            if (!bLocked && Node->bLocked)
                continue;
            if (PunkBuster == 1) {
                if (!Node->bPunkBuster)
                    continue;
            } else if (PunkBuster == -1) {
                if (Node->bPunkBuster)
                    continue;
            }
            if (!bAnyVersion) {
                if (CompareVersion(*GetCurrentVersion(), Node))
                    continue;
            }
            if (Node->bGamesInARow)
                continue;
            if (MapName.Len()) {
                UBOOL bOther;
                {
                    FString Map(Node->MapName);
                    bOther = MapName != Map;
                }
                if (bOther)
                    continue;
            }
            if (bCheckBlackList) {
                UBOOL bListed = 0;
                for (INT i = 0; i < Client->BannedNames.Num(); i++) {
                    if (!appStricmp(Node->Name, Client->BannedNames(i).Name)) {
                        bListed = 1;
                        break;
                    }
                }
                if (bListed)
                    continue;
            }
            if (Node->HostLevel + Node->LevelRange < PlayerLevel)
                continue;
            if (Node->HostLevel - Node->LevelRange > PlayerLevel)
                continue;
            if (Tutor != ANY) {
                if (Tutor == 0) {
                    if (Node->bTutorMode)
                        continue;
                } else if (Tutor == 1) {
                    if (!Node->bTutorMode)
                        continue;
                }
            }
            if (Alternate != ANY) {
                if (Alternate == 0) {
                    if (Node->bAlternateMode)
                        continue;
                } else if (Alternate == 1) {
                    if (!Node->bAlternateMode)
                        continue;
                }
            }
            if (PlayerTime >= 0 && Node->PlayerTime < PlayerTime - PLAYER_TIME_RANGE
                && PlayerTime + PLAYER_TIME_RANGE > Node->PlayerTime)
                continue;
            if (LadderGame != ANY && LadderGame != Node->LadderGame)
                continue;
            for (LobbyIndex = 0; LobbyIndex < MatchQueryGetNumMatch(0); LobbyIndex++) {
                INT Bracket = GetLevelBracket(Matches(LobbyIndex).Ping);
                INT NewBracket = GetLevelBracket(Node->Ping);
                if (NewBracket > Bracket)
                    continue;
                if (NewBracket < Bracket)
                    break;
                INT Slots = Matches(LobbyIndex).NumPlayers;
                if (Node->NumPlayers < Slots)
                    continue;
                if (Node->NumPlayers > Slots)
                    break;
                if (Node->Ping > Matches(LobbyIndex).Ping)
                    continue;
                if (Node->Ping < Matches(LobbyIndex).Ping)
                    break;
            }
            if (LobbyIndex < MatchQueryGetNumMatch(0)) {
                Matches.Insert(LobbyIndex);
                Matches(LobbyIndex) = *Node;
            } else {
                Matches.AddItem(*Node);
            }
        }
    }
    return Matches.Num();
}

// Scaffolding for the link, not part of the unit.
INT Driver_MatchQuery(UGameServiceSubsystem *Service, const FString &Text, const INT *Values)
{
    return Service->UGameServiceSubsystem::MatchQuery(Text, Values[0], Values[1], Values[2],
                                                      Values[3], Values[4], Values[5], Text,
                                                      Values[6], Values[7], Values[8], Values[9],
                                                      Values[10], Values[11], Values[12],
                                                      Values[13], Values[14]);
}

// This file is never a unit of its own. It gives the link the register convention of the call.

// The link reads the functions below as context. Other sources record them.

// FArray::Insert
void FArray::Insert(INT Index, INT Count, INT ElementSize)
{
    INT OldNum = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Insert");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    memmove((BYTE *)Data + (Index + Count) * ElementSize, (BYTE *)Data + Index * ElementSize,
            (OldNum - Index) * ElementSize);
}

// FString::operator!=
UBOOL FString::operator!=(const FString &Other) const
{
    return appStricmp(**this, *Other) != 0;
}

// Retail calls the operator with the ordinary calling convention.
UBOOL (FString::*GStringLinkNotEqual)(const FString &) const = &FString::operator!=;
