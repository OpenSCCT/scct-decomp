// game_service_matches.cpp -- joining a match
#include "gameservice_match.h"
#include "../object/known_match.h"

// UGameServiceSubsystem::MatchQueryJoinMatch
void UGameServiceSubsystem::MatchQueryJoinMatch(INT MatchIndex, INT Viewport, FString Parameters,
    FString Password)
{
    Client->SetGamePassword(appToAnsi(*Password, 0));
    TravelOptions = Parameters;
    Player = (UPlayer *)Viewport;
    Client->JoinMatch(Matches(MatchIndex).GroupId, Matches(MatchIndex).LobbyId,
        Matches(MatchIndex).RoomId, 0);
}

// UGameServiceSubsystem::JoinMatchWithIp
void UGameServiceSubsystem::JoinMatchWithIp(INT Viewport, FString Parameters, FString Password)
{
    Client->SetGamePassword(appToAnsi(*Password, 0));
    TravelOptions = Parameters;
    Player = (UPlayer *)Viewport;
    Client->JoinMatch(GKnownGroup, GKnownLobby, GKnownMatch, 1);
}

// Scaffolding for the link, not part of the unit.
void Driver_JoinMatch(UGameServiceSubsystem *Service, const FString *Text, INT Index)
{
    Service->UGameServiceSubsystem::MatchQueryJoinMatch(Index, 1, Text[0], Text[1]);
    Service->UGameServiceSubsystem::JoinMatchWithIp(Index, Text[2], Text[3]);
}
