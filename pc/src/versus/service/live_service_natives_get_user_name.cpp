// live_service_natives_get_user_name.cpp -- USXBoxLiveRef natives that forward to the online
// service
//
// Each native reads its parameters and calls one method of the matchmaking subsystem.
#include "../build.h"
#include "../core/containers.h"
#include "../script/script_frame.h"
#include "live_service.h"

// USXBoxLiveRef::execGetUserName
void USXBoxLiveRef::execGetUserName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(UserIndex);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetUserName(UserIndex);
}

// USXBoxLiveRef::execGetLobbyName
void USXBoxLiveRef::execGetLobbyName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetLobbyName(Index);
}

// USXBoxLiveRef::execMatchQueryGetMapAmateur
void USXBoxLiveRef::execMatchQueryGetMapAmateur(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetMapAmateur(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetGameMode
void USXBoxLiveRef::execMatchQueryGetGameMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetGameMode(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryIsLadderGame
void USXBoxLiveRef::execMatchQueryIsLadderGame(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsLadderGame(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetGameLevel
void USXBoxLiveRef::execMatchQueryGetGameLevel(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetGameLevel(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetGameState
void USXBoxLiveRef::execMatchQueryGetGameState(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetGameState(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetTimeRemaining
void USXBoxLiveRef::execMatchQueryGetTimeRemaining(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetTimeRemaining(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryIsSpyAvailable
void USXBoxLiveRef::execMatchQueryIsSpyAvailable(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsSpyAvailable(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryIsSentryAvailable
void USXBoxLiveRef::execMatchQueryIsSentryAvailable(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsSentryAvailable(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetNumSlotsUsed
void USXBoxLiveRef::execMatchQueryGetNumSlotsUsed(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetNumSlotsUsed(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetMaxPlayers
void USXBoxLiveRef::execMatchQueryGetMaxPlayers(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetMaxPlayers(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetNbrPlayers
void USXBoxLiveRef::execMatchQueryGetNbrPlayers(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetNbrPlayers(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetbGamesInARowPlaying
void USXBoxLiveRef::execMatchQueryGetbGamesInARowPlaying(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result =
        unk_3923c0->Matchmaking->MatchQueryGetbGamesInARowPlaying(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetNumSlotsFree
void USXBoxLiveRef::execMatchQueryGetNumSlotsFree(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetNumSlotsFree(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetPrivateSlotsFree
void USXBoxLiveRef::execMatchQueryGetPrivateSlotsFree(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetPrivateSlotsFree(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetPublicSlotsFree
void USXBoxLiveRef::execMatchQueryGetPublicSlotsFree(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetPublicSlotsFree(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetPrivateSlotsUsed
void USXBoxLiveRef::execMatchQueryGetPrivateSlotsUsed(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetPrivateSlotsUsed(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetPublicSlotsUsed
void USXBoxLiveRef::execMatchQueryGetPublicSlotsUsed(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetPublicSlotsUsed(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryIsPunkBusterEnabled
void USXBoxLiveRef::execMatchQueryIsPunkBusterEnabled(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsPunkBusterEnabled(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryIsLocked
void USXBoxLiveRef::execMatchQueryIsLocked(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsLocked(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetCompatibilityVersion
void USXBoxLiveRef::execMatchQueryGetCompatibilityVersion(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->MatchQueryGetCompatibilityVersion(MatchIndex);
}

// USXBoxLiveRef::execActivateCdKey
void USXBoxLiveRef::execActivateCdKey(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(CdKeyId);
    P_FINISH;
    unk_3923c0->Matchmaking->ActivateCdKey(CdKeyId);
}

// USXBoxLiveRef::execGetResultPlayerName
void USXBoxLiveRef::execGetResultPlayerName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetResultPlayerName(Index);
}

// USXBoxLiveRef::execMatchSetServerName
void USXBoxLiveRef::execMatchSetServerName(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(ServerName);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetServerName(ServerName);
}

// USXBoxLiveRef::execMatchSetServerPassword
void USXBoxLiveRef::execMatchSetServerPassword(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(GameServerPassword);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetServerPassword(GameServerPassword);
}

// USXBoxLiveRef::execMatchSetMapName
void USXBoxLiveRef::execMatchSetMapName(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(MapName);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetMapName(MapName);
}

// USXBoxLiveRef::execMatchSetMapPublicName
void USXBoxLiveRef::execMatchSetMapPublicName(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(PublicName);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetMapPublicName(PublicName);
}

// USXBoxLiveRef::execBlackListGetName
void USXBoxLiveRef::execBlackListGetName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->BlackListGetName(Index);
}

// USXBoxLiveRef::execBLIgnorePlayer
void USXBoxLiveRef::execBLIgnorePlayer(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(PlayerName);
    P_FINISH;
    unk_3923c0->Matchmaking->BLIgnorePlayer(PlayerName);
}

// USXBoxLiveRef::execBLUnIgnorePlayer
void USXBoxLiveRef::execBLUnIgnorePlayer(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(PlayerName);
    P_FINISH;
    unk_3923c0->Matchmaking->BLUnIgnorePlayer(PlayerName);
}

// USXBoxLiveRef::execAddFriend
void USXBoxLiveRef::execAddFriend(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(PlayerName);
    P_FINISH;
    unk_3923c0->Matchmaking->AddFriend(PlayerName);
}

// USXBoxLiveRef::execGetFriendName
void USXBoxLiveRef::execGetFriendName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetFriendName(FriendIndex);
}

// USXBoxLiveRef::execGetInvitePassword
void USXBoxLiveRef::execGetInvitePassword(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetInvitePassword(Index);
}

// USXBoxLiveRef::execGetFriendGameTitle
void USXBoxLiveRef::execGetFriendGameTitle(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetFriendGameTitle(FriendIndex);
}

// USXBoxLiveRef::execGetInviteSenderName
void USXBoxLiveRef::execGetInviteSenderName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(InviteIndex);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetInviteSenderName(InviteIndex);
}

// USXBoxLiveRef::execRecentPlayerGetName
void USXBoxLiveRef::execRecentPlayerGetName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->RecentPlayerGetName(Index);
}

// USXBoxLiveRef::execDownloadContent
void USXBoxLiveRef::execDownloadContent(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(ProfileName);
    P_FINISH;
    unk_3923c0->Matchmaking->DownloadContent(ProfileName);
}

// USXBoxLiveRef::execLadderDyn_GetPlayerScore
void USXBoxLiveRef::execLadderDyn_GetPlayerScore(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Team);
    P_GET_INT(Mode);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->LadderDyn_GetPlayerScore(Team, Mode);
}

// USXBoxLiveRef::execLadderDyn_GetPlayerLevel
void USXBoxLiveRef::execLadderDyn_GetPlayerLevel(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Team);
    P_GET_INT(Mode);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->LadderDyn_GetPlayerLevel(Team, Mode);
}

// USXBoxLiveRef::execMatchQueryIsTutoratMode
void USXBoxLiveRef::execMatchQueryIsTutoratMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsTutoratMode(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryIsAlternateMode
void USXBoxLiveRef::execMatchQueryIsAlternateMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsAlternateMode(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryIsDedicatedServerMode
void USXBoxLiveRef::execMatchQueryIsDedicatedServerMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(INT *)Result =
        unk_3923c0->Matchmaking->MatchQueryIsDedicatedServerMode(MatchIndex, LobbyIndex);
}
