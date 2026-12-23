// versus_gameservice_join_match.cpp -- joining a match
#include "versus_gameservice_match.h"
#include "versus_known_match.h"

// The match to join by its host's address: what the last answer to RequestMatchInfo said.

// UGameServiceSubsystem::MatchQueryJoinMatch
void UGameServiceSubsystem::MatchQueryJoinMatch(INT A, INT B, FString C, FString D)
{
    Client->SetGamePassword(appToAnsi(*D, 0));
    TravelOptions = C;
    Player = (UPlayer *)B;
    Client->JoinMatch(Matches(A).unk_4, Matches(A).RoomId, Matches(A).GroupId, 0);
}

// UGameServiceSubsystem::JoinMatchWithIp
void UGameServiceSubsystem::JoinMatchWithIp(INT A, FString B, FString C)
{
    Client->SetGamePassword(appToAnsi(*C, 0));
    TravelOptions = B;
    Player = (UPlayer *)A;
    Client->JoinMatch(GKnownGroup, GKnownLobby, GKnownMatch, 1);
}

// Scaffolding for the link, not part of the unit.
void Driver_JoinMatch(UGameServiceSubsystem *Service, const FString *Text, INT Index)
{
    Service->UGameServiceSubsystem::MatchQueryJoinMatch(Index, 1, Text[0], Text[1]);
    Service->UGameServiceSubsystem::JoinMatchWithIp(Index, Text[2], Text[3]);
}
