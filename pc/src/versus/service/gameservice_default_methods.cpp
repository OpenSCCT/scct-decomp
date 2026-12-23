// gameservice_default_methods.cpp -- UGameServiceSubsystem's virtual functions that do
// nothing or only pass a request on to its client
//
// Functions with the same body share one address in the program; each is written here once.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "gameservice_subsystem.h"

// UGameServiceSubsystem::MatchSetServerName. MatchSetServerPassword and DownloadContent share this
// body.
void UGameServiceSubsystem::MatchSetServerName(FString ServerName)
{
}

// UGameServiceSubsystem::AnswerGameInvite
void UGameServiceSubsystem::AnswerGameInvite(INT FriendIndex, INT Answer, INT Viewport,
    FString Parameters)
{
}

// UGameServiceSubsystem::VirtualSlot169
void UGameServiceSubsystem::VirtualSlot169(INT A, INT B, FString C)
{
}

// UGameServiceSubsystem::VirtualSlot202. VirtualSlot204 shares this body.
void UGameServiceSubsystem::VirtualSlot202(FString A, INT B, INT C, INT D)
{
}

// UGameServiceSubsystem::JoinLobby
void UGameServiceSubsystem::JoinLobby(INT Index)
{
    Client->JoinLobby(Index);
}

// UGameServiceSubsystem::LoadCdKeyInfo
BYTE UGameServiceSubsystem::LoadCdKeyInfo()
{
    return Client->LoadCDKey();
}

// UGameServiceSubsystem::VirtualSlot205: checks the player's CD key
void UGameServiceSubsystem::VirtualSlot205()
{
    Client->AuthorizeCDKey(0);
}

// UGameServiceSubsystem::TerminateMatch
void UGameServiceSubsystem::TerminateMatch()
{
    MatchQueryLeaveMatch();
}

// Scaffolding for the link, not part of the unit.
void Driver_DefaultMethods(UGameServiceSubsystem *Service, INT Lobby)
{
    Service->UGameServiceSubsystem::JoinLobby(Lobby);
    Service->UGameServiceSubsystem::LoadCdKeyInfo();
    Service->UGameServiceSubsystem::VirtualSlot205();
}
