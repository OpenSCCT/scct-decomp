// game_service_match_settings.cpp -- what a found match says of itself, and what this
// player's own match tells the service
//
// The functions are named after the natives of SBase.SXBoxLiveRef that call them. No native calls
// MatchSetTimeRemaining and MatchSetDedicatedServerMode; those two names are invented.
#include "gameservice.h"

enum { PORT_Unknown = 0xffff };             // an address the service has not given yet

// UGameServiceSubsystem::MatchQueryIsTutoratMode
INT UGameServiceSubsystem::MatchQueryIsTutoratMode(INT Index, INT Unused)
{
    return Matches(Index).bTutorMode;
}

// UGameServiceSubsystem::MatchQueryIsAlternateMode
INT UGameServiceSubsystem::MatchQueryIsAlternateMode(INT Index, INT Unused)
{
    return Matches(Index).bAlternateMode;
}

// UGameServiceSubsystem::MatchQueryIsDedicatedServerMode
INT UGameServiceSubsystem::MatchQueryIsDedicatedServerMode(INT Index, INT Unused)
{
    return Matches(Index).bDedicated;
}

// UGameServiceSubsystem::MatchQueryGetNumMatch
INT UGameServiceSubsystem::MatchQueryGetNumMatch(INT Unused)
{
    return Matches.Num();
}

// UGameServiceSubsystem::MatchQueryGetGameMode
INT UGameServiceSubsystem::MatchQueryGetGameMode(INT Index, INT Unused)
{
    return Matches(Index).GameMode;
}

// UGameServiceSubsystem::MatchQueryIsLadderGame
INT UGameServiceSubsystem::MatchQueryIsLadderGame(INT Index, INT Unused)
{
    return Matches(Index).LadderGame;
}

// UGameServiceSubsystem::MatchQueryGetMapAmateur
INT UGameServiceSubsystem::MatchQueryGetMapAmateur(INT Index, INT Unused)
{
    return Matches(Index).MapAmateur;
}

// UGameServiceSubsystem::MatchQueryGetGameLevel
INT UGameServiceSubsystem::MatchQueryGetGameLevel(INT Index, INT Unused)
{
    return Matches(Index).HostLevel;
}

// UGameServiceSubsystem::MatchQueryGetFinishedGamesRatio
INT UGameServiceSubsystem::MatchQueryGetFinishedGamesRatio(INT Index)
{
    return Matches(Index).Reliability;
}

// UGameServiceSubsystem::MatchQueryGetGameState
INT UGameServiceSubsystem::MatchQueryGetGameState(INT Index, INT Unused)
{
    return Matches(Index).GameState;
}

// UGameServiceSubsystem::MatchQueryGetTimeRemaining
INT UGameServiceSubsystem::MatchQueryGetTimeRemaining(INT Index, INT Unused)
{
    return Matches(Index).TimeRemaining;
}

// UGameServiceSubsystem::MatchQueryIsSpyAvailable
INT UGameServiceSubsystem::MatchQueryIsSpyAvailable(INT Index, INT Unused)
{
    return Matches(Index).bSpyAvailable;
}

// UGameServiceSubsystem::MatchQueryIsSentryAvailable
INT UGameServiceSubsystem::MatchQueryIsSentryAvailable(INT Index, INT Unused)
{
    return Matches(Index).bSentryAvailable;
}

// UGameServiceSubsystem::MatchQueryGetMaxPlayers
INT UGameServiceSubsystem::MatchQueryGetMaxPlayers(INT Index, INT Unused)
{
    return Matches(Index).MaxPlayers;
}

// UGameServiceSubsystem::MatchQueryGetNbrPlayers
INT UGameServiceSubsystem::MatchQueryGetNbrPlayers(INT Index, INT Unused)
{
    return Matches(Index).NumPlayers;
}

// UGameServiceSubsystem::MatchQueryGetbGamesInARowPlaying
INT UGameServiceSubsystem::MatchQueryGetbGamesInARowPlaying(INT Index, INT Unused)
{
    return Matches(Index).bGamesInARow;
}

// UGameServiceSubsystem::MatchQueryIsPunkBusterEnabled
INT UGameServiceSubsystem::MatchQueryIsPunkBusterEnabled(INT Index, INT Unused)
{
    return Matches(Index).bPunkBuster;
}

// UGameServiceSubsystem::MatchQueryIsLocked
INT UGameServiceSubsystem::MatchQueryIsLocked(INT Index, INT Unused)
{
    return Matches(Index).bLocked;
}

// UGameServiceSubsystem::MatchQueryGetPing
INT UGameServiceSubsystem::MatchQueryGetPing(INT Index)
{
    return Matches(Index).Ping;
}

// UGameServiceSubsystem::MatchQueryIsReachable
UBOOL UGameServiceSubsystem::MatchQueryIsReachable(INT Index)
{
    return Matches(Index).HostAddress.Port != PORT_Unknown;
}

// UGameServiceSubsystem::GetResultsCount
INT UGameServiceSubsystem::GetResultsCount()
{
    return Results.Num();
}

// UGameServiceSubsystem::MatchSetServerMaxPlayers
void UGameServiceSubsystem::MatchSetServerMaxPlayers(INT iMaxPlayers)
{
    Client->MaxPlayers = iMaxPlayers;
}

// UGameServiceSubsystem::MatchSetGameMode
void UGameServiceSubsystem::MatchSetGameMode(INT GameMode)
{
    Client->MatchInfo.GameMode = GameMode;
}

// UGameServiceSubsystem::MatchSetMapAmateur
void UGameServiceSubsystem::MatchSetMapAmateur(INT iAmateur)
{
    Client->MatchInfo.MapAmateur = iAmateur;
}

// UGameServiceSubsystem::MatchSetLadderGame
void UGameServiceSubsystem::MatchSetLadderGame(UBOOL bLadder)
{
    Client->MatchInfo.LadderGame = bLadder;
}

// UGameServiceSubsystem::MatchSetbGamesInARowPlaying
void UGameServiceSubsystem::MatchSetbGamesInARowPlaying(UBOOL bGamesInARow)
{
    Client->MatchInfo.bGamesInARow = bGamesInARow;
}

// UGameServiceSubsystem::MatchSetGameLevel
void UGameServiceSubsystem::MatchSetGameLevel(INT GameLevel)
{
    Client->MatchInfo.HostLevel = GameLevel;
}

// UGameServiceSubsystem::MatchSetGameLevelGap
void UGameServiceSubsystem::MatchSetGameLevelGap(INT LevelGap)
{
    Client->MatchInfo.LevelRange = LevelGap;
}

// UGameServiceSubsystem::MatchSetGameState
void UGameServiceSubsystem::MatchSetGameState(INT GameState)
{
    Client->MatchInfo.GameState = GameState;
}

// UGameServiceSubsystem::MatchSetTimeRemaining
void UGameServiceSubsystem::MatchSetTimeRemaining(INT TimeRemaining)
{
    Client->MatchInfo.TimeRemaining = TimeRemaining;
}

// UGameServiceSubsystem::MatchSetSpyAvailable
void UGameServiceSubsystem::MatchSetSpyAvailable(UBOOL bAvailable)
{
    Client->MatchInfo.bSpyAvailable = bAvailable;
}

// UGameServiceSubsystem::MatchSetSentryAvailable
void UGameServiceSubsystem::MatchSetSentryAvailable(UBOOL bAvailable)
{
    Client->MatchInfo.bSentryAvailable = bAvailable;
}

// UGameServiceSubsystem::IsLocked
UBOOL UGameServiceSubsystem::IsLocked()
{
    return Client->MatchInfo.bLocked != 0;
}

// UGameServiceSubsystem::ServerIsReachable
UBOOL UGameServiceSubsystem::ServerIsReachable()
{
    return Client->MatchInfo.HostAddress.Port != PORT_Unknown;
}

// UGameServiceSubsystem::MatchSetTutoratMode
void UGameServiceSubsystem::MatchSetTutoratMode(UBOOL bTuto)
{
    Client->MatchInfo.bTutorMode = bTuto;
}

// UGameServiceSubsystem::MatchSetAlternateMode
void UGameServiceSubsystem::MatchSetAlternateMode(UBOOL bAlternate)
{
    Client->MatchInfo.bAlternateMode = bAlternate;
}

// UGameServiceSubsystem::MatchSetDedicatedServerMode
void UGameServiceSubsystem::MatchSetDedicatedServerMode(UBOOL bDedicated)
{
    Client->MatchInfo.bDedicated = bDedicated;
}

// UGameServiceSubsystem::MatchSetPlayerTime
void UGameServiceSubsystem::MatchSetPlayerTime(INT iPlayerTime)
{
    Client->MatchInfo.PlayerTime = iPlayerTime;
}
