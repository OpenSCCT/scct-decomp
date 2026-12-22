// versus_gameservice_match_query.cpp -- UGameServiceSubsystem::MatchQuery
//
// The parameters named after the script ones are those of SBase.SXBoxLiveRef.MatchQuery at the
// same place; the names of the others are ours, after what the retail code tests with them.
#include "versus_gameservice.h"

#define ANY (-1)
#define PLAYER_TIME_RANGE 3600      // guess: seconds

// Destroys the elements and keeps the storage. A match has nothing to destroy.
template<> inline void TArray<FGameServiceMatch>::Reset()
{
    for (INT i = 0; i < ArrayNum; i++)
        (*this)(i).~FGameServiceMatch();
    ArrayNum = 0;
}

// Compares the version a match was made with to another; name invented.
inline INT CompareVersion(const TCHAR *Version, const FGameServiceMatch *Match)
{
    const TCHAR *MatchVersion = Match->unk_38c;
    return appStrcmp(MatchVersion, Version);
}

// UGameServiceSubsystem::GetLevelBracket: found matches are sorted by it. The function itself is
// recorded from versus_gameservice_level_bracket.cpp; retail calls it here.
__declspec(noinline) inline INT UGameServiceSubsystem::GetLevelBracket(INT Level)
{
    if (Level < 150)
        return 0;
    return Level >= 999 ? 2 : 1;
}

// UGameServiceSubsystem::MatchQuery
INT UGameServiceSubsystem::MatchQuery(FString MapName, INT GameModes, INT LadderGame,
                                      INT LowerLevel, INT UpperLevel, INT PlayerLevel,
                                      INT LobbyIndex, FString ServerName, INT Private, INT unk_1,
                                      INT unk_2, INT bAnyVersion, INT bFull, INT bCheckBlackList,
                                      INT Alternate, INT Tutor, INT PlayerTime)
{
    if (LobbyIndex == -1)
        return 0;
    Matches.Reset();
    if (LobbyIndex < Client->Lobbies->Num() && Client->Lobbies->Num() > 0) {
        FGameServiceMatchList &List = (*Client->Lobbies)(LobbyIndex).Matches;
        for (FGameServiceMatchNode *Node = List.Begin(); Node != List.End(); Node = Node->Next) {
            if (GameModes != ANY && !(GameModes & (1 << (Node->unk_1c - 4))))
                continue;
            if (!bFull && Node->unk_c == Node->unk_10)
                continue;
            if (!unk_1 && Node->unk_e0)
                continue;
            if (Private == 1) {
                if (!Node->unk_dc)
                    continue;
            } else if (Private == -1) {
                if (Node->unk_dc)
                    continue;
            }
            if (!bAnyVersion) {
                if (CompareVersion(*GetCurrentVersion(), Node))
                    continue;
            }
            if (Node->unk_f8)
                continue;
            if (MapName.Len()) {
                UBOOL bOther;
                {
                    FString Map(Node->unk_3c);
                    bOther = MapName != Map;
                }
                if (bOther)
                    continue;
            }
            if (bCheckBlackList) {
                UBOOL bListed = 0;
                for (INT i = 0; i < Client->BlackList.Num(); i++) {
                    if (!appStricmp(Node->unk_100, Client->BlackList(i).Name)) {
                        bListed = 1;
                        break;
                    }
                }
                if (bListed)
                    continue;
            }
            if (Node->unk_28 + Node->unk_e8 < PlayerLevel)
                continue;
            if (Node->unk_28 - Node->unk_e8 > PlayerLevel)
                continue;
            if (Alternate != ANY) {
                if (Alternate == 0) {
                    if (Node->unk_ec)
                        continue;
                } else if (Alternate == 1) {
                    if (!Node->unk_ec)
                        continue;
                }
            }
            if (Tutor != ANY) {
                if (Tutor == 0) {
                    if (Node->unk_f0)
                        continue;
                } else if (Tutor == 1) {
                    if (!Node->unk_f0)
                        continue;
                }
            }
            if (PlayerTime >= 0 && Node->unk_fc < PlayerTime - PLAYER_TIME_RANGE
                && PlayerTime + PLAYER_TIME_RANGE > Node->unk_fc)
                continue;
            if (LadderGame != ANY && LadderGame != Node->unk_20)
                continue;
            for (LobbyIndex = 0; LobbyIndex < MatchQueryGetNumMatch(0); LobbyIndex++) {
                INT Bracket = GetLevelBracket(Matches(LobbyIndex).unk_18);
                INT NewBracket = GetLevelBracket(Node->unk_18);
                if (NewBracket > Bracket)
                    continue;
                if (NewBracket < Bracket)
                    break;
                INT Slots = Matches(LobbyIndex).unk_c;
                if (Node->unk_c < Slots)
                    continue;
                if (Node->unk_c > Slots)
                    break;
                if (Node->unk_18 > Matches(LobbyIndex).unk_18)
                    continue;
                if (Node->unk_18 < Matches(LobbyIndex).unk_18)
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
