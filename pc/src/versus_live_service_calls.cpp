// versus_live_service_calls.cpp -- USXBoxLiveRef natives that pass at most one value to the service
//
// Each native reads its parameter, if it has one, and calls one method of the matchmaking
// subsystem. The native's name, parameter and result are those of the retail script package.
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_script.h"
#include "versus_live_service.h"

// USXBoxLiveRef::execGetUserCount
void USXBoxLiveRef::execGetUserCount(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetUserCount();
}

// USXBoxLiveRef::execIsUserPasscodeNeeded
void USXBoxLiveRef::execIsUserPasscodeNeeded(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(UserIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->IsUserPasscodeNeeded(UserIndex);
}

// USXBoxLiveRef::execRemoveAccount
void USXBoxLiveRef::execRemoveAccount(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(UserIndex);
    P_FINISH;
    unk_3923c0->Matchmaking->RemoveAccount(UserIndex);
}

// USXBoxLiveRef::execGetLobbyCount
void USXBoxLiveRef::execGetLobbyCount(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetLobbyCount();
}

// USXBoxLiveRef::execGetLobbyUserCount
void USXBoxLiveRef::execGetLobbyUserCount(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetLobbyUserCount(Index);
}

// USXBoxLiveRef::execJoinLobby
void USXBoxLiveRef::execJoinLobby(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    unk_3923c0->Matchmaking->JoinLobby(Index);
}

// USXBoxLiveRef::execLeaveLobby
void USXBoxLiveRef::execLeaveLobby(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->LeaveLobby();
}

// USXBoxLiveRef::execRefreshServerListOnLobby
void USXBoxLiveRef::execRefreshServerListOnLobby(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iLobbyIndex);
    P_FINISH;
    unk_3923c0->Matchmaking->RefreshServerListOnLobby(iLobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetNumMatch
void USXBoxLiveRef::execMatchQueryGetNumMatch(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iLobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetNumMatch(iLobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetFinishedGamesRatio
void USXBoxLiveRef::execMatchQueryGetFinishedGamesRatio(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetFinishedGamesRatio(Index);
}

// USXBoxLiveRef::execMatchQueryGetPing
void USXBoxLiveRef::execMatchQueryGetPing(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetPing(Index);
}

// USXBoxLiveRef::execMatchQueryLeaveMatch
void USXBoxLiveRef::execMatchQueryLeaveMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->MatchQueryLeaveMatch();
}

// USXBoxLiveRef::execMatchQueryIsReachable
void USXBoxLiveRef::execMatchQueryIsReachable(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iMatchIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->MatchQueryIsReachable(iMatchIndex);
}

// USXBoxLiveRef::execMatchConnected
void USXBoxLiveRef::execMatchConnected(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->MatchConnected();
}

// USXBoxLiveRef::execStartMatch
void USXBoxLiveRef::execStartMatch(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AGameReplicationInfo, GRI);
    P_FINISH;
    unk_3923c0->Matchmaking->StartMatch(GRI);
}

// USXBoxLiveRef::execMatchFinished
void USXBoxLiveRef::execMatchFinished(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AGameReplicationInfo, GRI);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchFinished(GRI);
}

// USXBoxLiveRef::execNotifyPlayerDisconnection
void USXBoxLiveRef::execNotifyPlayerDisconnection(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(APlayerReplicationInfo, PRI);
    P_FINISH;
    unk_3923c0->Matchmaking->NotifyPlayerDisconnection(PRI);
}

// USXBoxLiveRef::execGetResultsCount
void USXBoxLiveRef::execGetResultsCount(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetResultsCount();
}

// USXBoxLiveRef::execTerminateMatch
void USXBoxLiveRef::execTerminateMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->TerminateMatch();
}

// USXBoxLiveRef::execUpdateMatch
void USXBoxLiveRef::execUpdateMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->UpdateMatch();
}

// USXBoxLiveRef::execMatchSetServerMaxPlayers
void USXBoxLiveRef::execMatchSetServerMaxPlayers(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iMaxPlayers);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetServerMaxPlayers(iMaxPlayers);
}

// USXBoxLiveRef::execMatchSetMapAmateur
void USXBoxLiveRef::execMatchSetMapAmateur(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iAmateur);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetMapAmateur(iAmateur);
}

// USXBoxLiveRef::execMatchSetGameMode
void USXBoxLiveRef::execMatchSetGameMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(GameMode);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetGameMode(GameMode);
}

// USXBoxLiveRef::execMatchSetbGamesInARowPlaying
void USXBoxLiveRef::execMatchSetbGamesInARowPlaying(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bGamesInARow);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetbGamesInARowPlaying(bGamesInARow);
}

// USXBoxLiveRef::execMatchSetGameLevel
void USXBoxLiveRef::execMatchSetGameLevel(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(GameLevel);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetGameLevel(GameLevel);
}

// USXBoxLiveRef::execMatchSetGameLevelGap
void USXBoxLiveRef::execMatchSetGameLevelGap(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(LevelGap);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetGameLevelGap(LevelGap);
}

// USXBoxLiveRef::execMatchSetGameState
void USXBoxLiveRef::execMatchSetGameState(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(GameState);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetGameState(GameState);
}

// USXBoxLiveRef::execMatchSetNbPublicSlots
void USXBoxLiveRef::execMatchSetNbPublicSlots(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbSlots);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetNbPublicSlots(NbSlots);
}

// USXBoxLiveRef::execMatchSetNbPrivateSlots
void USXBoxLiveRef::execMatchSetNbPrivateSlots(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbSlots);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetNbPrivateSlots(NbSlots);
}

// USXBoxLiveRef::execMatchFillPublicSlots
void USXBoxLiveRef::execMatchFillPublicSlots(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbSlots);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchFillPublicSlots(NbSlots);
}

// USXBoxLiveRef::execMatchFillPrivateSlots
void USXBoxLiveRef::execMatchFillPrivateSlots(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbSlots);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchFillPrivateSlots(NbSlots);
}

// USXBoxLiveRef::execMatchGetAvailablePublicSlots
void USXBoxLiveRef::execMatchGetAvailablePublicSlots(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchGetAvailablePublicSlots();
}

// USXBoxLiveRef::execMatchGetAvailablePrivateSlots
void USXBoxLiveRef::execMatchGetAvailablePrivateSlots(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchGetAvailablePrivateSlots();
}

// USXBoxLiveRef::execBlackListGetNum
void USXBoxLiveRef::execBlackListGetNum(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->BlackListGetNum();
}

// USXBoxLiveRef::execGetNbFriendsInList
void USXBoxLiveRef::execGetNbFriendsInList(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetNbFriendsInList();
}

// USXBoxLiveRef::execGetFriendStatus
void USXBoxLiveRef::execGetFriendStatus(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetFriendStatus(Index);
}

// USXBoxLiveRef::execGetPlayerStatus
void USXBoxLiveRef::execGetPlayerStatus(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetPlayerStatus(Index);
}

// USXBoxLiveRef::execGetFriendIDRoom
void USXBoxLiveRef::execGetFriendIDRoom(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetFriendIDRoom(Index);
}

// USXBoxLiveRef::execGetFriendIDLobby
void USXBoxLiveRef::execGetFriendIDLobby(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetFriendIDLobby(Index);
}

// USXBoxLiveRef::execGetGroupInfo
void USXBoxLiveRef::execGetGroupInfo(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    unk_3923c0->Matchmaking->GetGroupInfo(Index);
}

// USXBoxLiveRef::execGameIsFinished
void USXBoxLiveRef::execGameIsFinished(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->GameIsFinished();
}

// USXBoxLiveRef::execCurrentInvitationDelete
void USXBoxLiveRef::execCurrentInvitationDelete(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->CurrentInvitationDelete();
}

// USXBoxLiveRef::execGetFriendLobbyIndex
void USXBoxLiveRef::execGetFriendLobbyIndex(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetFriendLobbyIndex();
}

// USXBoxLiveRef::execGetInvitationLobbyIndex
void USXBoxLiveRef::execGetInvitationLobbyIndex(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(InvitationIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetInvitationLobbyIndex(InvitationIndex);
}

// USXBoxLiveRef::execSetJoinFromFriend
void USXBoxLiveRef::execSetJoinFromFriend(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(JoinFromFriend);
    P_FINISH;
    unk_3923c0->Matchmaking->SetJoinFromFriend(JoinFromFriend);
}

// USXBoxLiveRef::execGetLastIndexFriendUpdated
void USXBoxLiveRef::execGetLastIndexFriendUpdated(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetLastIndexFriendUpdated();
}

// USXBoxLiveRef::execGetLastIndexInvitationUpdated
void USXBoxLiveRef::execGetLastIndexInvitationUpdated(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetLastIndexInvitationUpdated();
}

// USXBoxLiveRef::execIsFriendAlreadyInRoom
void USXBoxLiveRef::execIsFriendAlreadyInRoom(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->IsFriendAlreadyInRoom(Index);
}

// USXBoxLiveRef::execGetInvitationSearchedIndex
void USXBoxLiveRef::execGetInvitationSearchedIndex(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetInvitationSearchedIndex();
}

// USXBoxLiveRef::execSendInvitationToAFriend
void USXBoxLiveRef::execSendInvitationToAFriend(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    unk_3923c0->Matchmaking->SendInvitationToAFriend(Index);
}

// USXBoxLiveRef::execServerStartGame
void USXBoxLiveRef::execServerStartGame(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->ServerStartGame();
}

// USXBoxLiveRef::execIsGameInvitePending
void USXBoxLiveRef::execIsGameInvitePending(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->IsGameInvitePending();
}

// USXBoxLiveRef::execOpenGameInviteList
void USXBoxLiveRef::execOpenGameInviteList(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbFriends);
    P_FINISH;
    unk_3923c0->Matchmaking->OpenGameInviteList(NbFriends);
}

// USXBoxLiveRef::execAddToGameInviteList
void USXBoxLiveRef::execAddToGameInviteList(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    unk_3923c0->Matchmaking->AddToGameInviteList(FriendIndex);
}

// USXBoxLiveRef::execSendGameInviteList
void USXBoxLiveRef::execSendGameInviteList(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->SendGameInviteList();
}

// USXBoxLiveRef::execFriendCancelGameInvite
void USXBoxLiveRef::execFriendCancelGameInvite(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    unk_3923c0->Matchmaking->FriendCancelGameInvite(FriendIndex);
}

// USXBoxLiveRef::execRemoveFriend
void USXBoxLiveRef::execRemoveFriend(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    unk_3923c0->Matchmaking->RemoveFriend(FriendIndex);
}

// USXBoxLiveRef::execRemoveRedundantInvitation
void USXBoxLiveRef::execRemoveRedundantInvitation(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    unk_3923c0->Matchmaking->RemoveRedundantInvitation(Index);
}

// USXBoxLiveRef::execFriendIsOnline
void USXBoxLiveRef::execFriendIsOnline(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->FriendIsOnline(FriendIndex);
}

// USXBoxLiveRef::execFriendIsPlaying
void USXBoxLiveRef::execFriendIsPlaying(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->FriendIsPlaying(FriendIndex);
}

// USXBoxLiveRef::execFriendIsJoinable
void USXBoxLiveRef::execFriendIsJoinable(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->FriendIsJoinable(FriendIndex);
}

// USXBoxLiveRef::execFriendHasVoice
void USXBoxLiveRef::execFriendHasVoice(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->FriendHasVoice(FriendIndex);
}

// USXBoxLiveRef::execHasReceivedInviteFrom
void USXBoxLiveRef::execHasReceivedInviteFrom(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->HasReceivedInviteFrom(FriendIndex);
}

// USXBoxLiveRef::execHasSentInviteTo
void USXBoxLiveRef::execHasSentInviteTo(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->HasSentInviteTo(FriendIndex);
}

// USXBoxLiveRef::execHasReceivedRequestFrom
void USXBoxLiveRef::execHasReceivedRequestFrom(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->HasReceivedRequestFrom(FriendIndex);
}

// USXBoxLiveRef::execHasSentRequestTo
void USXBoxLiveRef::execHasSentRequestTo(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->HasSentRequestTo(FriendIndex);
}

// USXBoxLiveRef::execGetInviteCount
void USXBoxLiveRef::execGetInviteCount(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetInviteCount();
}

// USXBoxLiveRef::execRecentPlayerGetNum
void USXBoxLiveRef::execRecentPlayerGetNum(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->RecentPlayerGetNum();
}

// USXBoxLiveRef::execLadderDyn_GetPlayersCount
void USXBoxLiveRef::execLadderDyn_GetPlayersCount(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Mode);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->LadderDyn_GetPlayersCount(Mode);
}

// USXBoxLiveRef::execLadderDyn_GetPlayerFinishedGamesRatio
void USXBoxLiveRef::execLadderDyn_GetPlayerFinishedGamesRatio(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->LadderDyn_GetPlayerFinishedGamesRatio();
}

// USXBoxLiveRef::execLadderSta_GetPlayersCount
void USXBoxLiveRef::execLadderSta_GetPlayersCount(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(GameMode);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->LadderSta_GetPlayersCount(GameMode);
}

// USXBoxLiveRef::execServerIsReachable
void USXBoxLiveRef::execServerIsReachable(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->ServerIsReachable();
}

// USXBoxLiveRef::execGetServerPublicPort
void USXBoxLiveRef::execGetServerPublicPort(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetServerPublicPort();
}

// USXBoxLiveRef::execIsLocked
void USXBoxLiveRef::execIsLocked(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->Matchmaking->IsLocked();
}

// USXBoxLiveRef::execMatchSetTutoratMode
void USXBoxLiveRef::execMatchSetTutoratMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bTuto);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetTutoratMode(bTuto);
}

// USXBoxLiveRef::execMatchSetAlternateMode
void USXBoxLiveRef::execMatchSetAlternateMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bAlternate);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetAlternateMode(bAlternate);
}

// USXBoxLiveRef::execMatchSetPlayerTime
void USXBoxLiveRef::execMatchSetPlayerTime(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iPlayerTime);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetPlayerTime(iPlayerTime);
}
