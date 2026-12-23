// versus_live_service_calls.cpp -- USXBoxLiveRef natives that pass at most one value to the service
//
// Each native reads its parameter, if it has one, and calls one method of the matchmaking
// subsystem. The native's name, parameter and result are those of the retail script package.
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_script.h"
#include "versus_live_service_accounts.h"

// USXBoxLiveRef::execGetUserCount
void USXBoxLiveRef::execGetUserCount(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetUserCount();
}

// USXBoxLiveRef::execIsUserPasscodeNeeded
void USXBoxLiveRef::execIsUserPasscodeNeeded(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(UserIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->IsUserPasscodeNeeded(UserIndex);
}

// USXBoxLiveRef::execRemoveAccount
void USXBoxLiveRef::execRemoveAccount(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(UserIndex);
    P_FINISH;
    unk_3923c0->unk_40->RemoveAccount(UserIndex);
}

// USXBoxLiveRef::execGetLobbyCount
void USXBoxLiveRef::execGetLobbyCount(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetLobbyCount();
}

// USXBoxLiveRef::execGetLobbyUserCount
void USXBoxLiveRef::execGetLobbyUserCount(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetLobbyUserCount(Index);
}

// USXBoxLiveRef::execJoinLobby
void USXBoxLiveRef::execJoinLobby(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    unk_3923c0->unk_40->JoinLobby(Index);
}

// USXBoxLiveRef::execLeaveLobby
void USXBoxLiveRef::execLeaveLobby(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->unk_40->LeaveLobby();
}

// USXBoxLiveRef::execRefreshServerListOnLobby
void USXBoxLiveRef::execRefreshServerListOnLobby(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iLobbyIndex);
    P_FINISH;
    unk_3923c0->unk_40->RefreshServerListOnLobby(iLobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetNumMatch
void USXBoxLiveRef::execMatchQueryGetNumMatch(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iLobbyIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->MatchQueryGetNumMatch(iLobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetFinishedGamesRatio
void USXBoxLiveRef::execMatchQueryGetFinishedGamesRatio(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->MatchQueryGetFinishedGamesRatio(Index);
}

// USXBoxLiveRef::execMatchQueryGetPing
void USXBoxLiveRef::execMatchQueryGetPing(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->MatchQueryGetPing(Index);
}

// USXBoxLiveRef::execMatchQueryLeaveMatch
void USXBoxLiveRef::execMatchQueryLeaveMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->unk_40->LeaveMatch();
}

// USXBoxLiveRef::execMatchQueryIsReachable
void USXBoxLiveRef::execMatchQueryIsReachable(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iMatchIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->MatchQueryIsReachable(iMatchIndex);
}

// USXBoxLiveRef::execMatchConnected
void USXBoxLiveRef::execMatchConnected(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->unk_40->MatchConnected();
}

// USXBoxLiveRef::execStartMatch
void USXBoxLiveRef::execStartMatch(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AGameReplicationInfo, GRI);
    P_FINISH;
    unk_3923c0->unk_40->StartMatch(GRI);
}

// USXBoxLiveRef::execMatchFinished
void USXBoxLiveRef::execMatchFinished(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AGameReplicationInfo, GRI);
    P_FINISH;
    unk_3923c0->unk_40->MatchFinished(GRI);
}

// USXBoxLiveRef::execNotifyPlayerDisconnection
void USXBoxLiveRef::execNotifyPlayerDisconnection(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(APlayerReplicationInfo, PRI);
    P_FINISH;
    unk_3923c0->unk_40->NotifyPlayerDisconnection(PRI);
}

// USXBoxLiveRef::execGetResultsCount
void USXBoxLiveRef::execGetResultsCount(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetResultsCount();
}

// USXBoxLiveRef::execTerminateMatch
void USXBoxLiveRef::execTerminateMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->unk_40->TerminateMatch();
}

// USXBoxLiveRef::execUpdateMatch
void USXBoxLiveRef::execUpdateMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->unk_40->UpdateMatch();
}

// USXBoxLiveRef::execMatchSetServerMaxPlayers
void USXBoxLiveRef::execMatchSetServerMaxPlayers(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iMaxPlayers);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetServerMaxPlayers(iMaxPlayers);
}

// USXBoxLiveRef::execMatchSetMapAmateur
void USXBoxLiveRef::execMatchSetMapAmateur(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iAmateur);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetMapAmateur(iAmateur);
}

// USXBoxLiveRef::execMatchSetGameMode
void USXBoxLiveRef::execMatchSetGameMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(GameMode);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetGameMode(GameMode);
}

// USXBoxLiveRef::execMatchSetbGamesInARowPlaying
void USXBoxLiveRef::execMatchSetbGamesInARowPlaying(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bGamesInARow);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetbGamesInARowPlaying(bGamesInARow);
}

// USXBoxLiveRef::execMatchSetGameLevel
void USXBoxLiveRef::execMatchSetGameLevel(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(GameLevel);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetGameLevel(GameLevel);
}

// USXBoxLiveRef::execMatchSetGameLevelGap
void USXBoxLiveRef::execMatchSetGameLevelGap(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(LevelGap);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetGameLevelGap(LevelGap);
}

// USXBoxLiveRef::execMatchSetGameState
void USXBoxLiveRef::execMatchSetGameState(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(GameState);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetGameState(GameState);
}

// USXBoxLiveRef::execMatchSetNbPublicSlots
void USXBoxLiveRef::execMatchSetNbPublicSlots(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbSlots);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetNbPublicSlots(NbSlots);
}

// USXBoxLiveRef::execMatchSetNbPrivateSlots
void USXBoxLiveRef::execMatchSetNbPrivateSlots(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbSlots);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetNbPrivateSlots(NbSlots);
}

// USXBoxLiveRef::execMatchFillPublicSlots
void USXBoxLiveRef::execMatchFillPublicSlots(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbSlots);
    P_FINISH;
    unk_3923c0->unk_40->MatchFillPublicSlots(NbSlots);
}

// USXBoxLiveRef::execMatchFillPrivateSlots
void USXBoxLiveRef::execMatchFillPrivateSlots(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbSlots);
    P_FINISH;
    unk_3923c0->unk_40->MatchFillPrivateSlots(NbSlots);
}

// USXBoxLiveRef::execMatchGetAvailablePublicSlots
void USXBoxLiveRef::execMatchGetAvailablePublicSlots(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->MatchGetAvailablePublicSlots();
}

// USXBoxLiveRef::execMatchGetAvailablePrivateSlots
void USXBoxLiveRef::execMatchGetAvailablePrivateSlots(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->MatchGetAvailablePrivateSlots();
}

// USXBoxLiveRef::execBlackListGetNum
void USXBoxLiveRef::execBlackListGetNum(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->BlackListGetNum();
}

// USXBoxLiveRef::execGetNbFriendsInList
void USXBoxLiveRef::execGetNbFriendsInList(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetNbFriendsInList();
}

// USXBoxLiveRef::execGetFriendStatus
void USXBoxLiveRef::execGetFriendStatus(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetFriendStatus(Index);
}

// USXBoxLiveRef::execGetPlayerStatus
void USXBoxLiveRef::execGetPlayerStatus(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetPlayerStatus(Index);
}

// USXBoxLiveRef::execGetFriendIDRoom
void USXBoxLiveRef::execGetFriendIDRoom(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetFriendIDRoom(Index);
}

// USXBoxLiveRef::execGetFriendIDLobby
void USXBoxLiveRef::execGetFriendIDLobby(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetFriendIDLobby(Index);
}

// USXBoxLiveRef::execGetGroupInfo
void USXBoxLiveRef::execGetGroupInfo(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    unk_3923c0->unk_40->GetGroupInfo(Index);
}

// USXBoxLiveRef::execGameIsFinished
void USXBoxLiveRef::execGameIsFinished(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->unk_40->GameIsFinished();
}

// USXBoxLiveRef::execCurrentInvitationDelete
void USXBoxLiveRef::execCurrentInvitationDelete(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->unk_40->CurrentInvitationDelete();
}

// USXBoxLiveRef::execGetFriendLobbyIndex
void USXBoxLiveRef::execGetFriendLobbyIndex(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetFriendLobbyIndex();
}

// USXBoxLiveRef::execGetInvitationLobbyIndex
void USXBoxLiveRef::execGetInvitationLobbyIndex(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(InvitationIndex);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetInvitationLobbyIndex(InvitationIndex);
}

// USXBoxLiveRef::execSetJoinFromFriend
void USXBoxLiveRef::execSetJoinFromFriend(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(JoinFromFriend);
    P_FINISH;
    unk_3923c0->unk_40->SetJoinFromFriend(JoinFromFriend);
}

// USXBoxLiveRef::execGetLastIndexFriendUpdated
void USXBoxLiveRef::execGetLastIndexFriendUpdated(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetLastIndexFriendUpdated();
}

// USXBoxLiveRef::execGetLastIndexInvitationUpdated
void USXBoxLiveRef::execGetLastIndexInvitationUpdated(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetLastIndexInvitationUpdated();
}

// USXBoxLiveRef::execIsFriendAlreadyInRoom
void USXBoxLiveRef::execIsFriendAlreadyInRoom(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->IsFriendAlreadyInRoom(Index);
}

// USXBoxLiveRef::execGetInvitationSearchedIndex
void USXBoxLiveRef::execGetInvitationSearchedIndex(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetInvitationSearchedIndex();
}

// USXBoxLiveRef::execSendInvitationToAFriend
void USXBoxLiveRef::execSendInvitationToAFriend(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    unk_3923c0->unk_40->SendInvitationToAFriend(Index);
}

// USXBoxLiveRef::execServerStartGame
void USXBoxLiveRef::execServerStartGame(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->unk_40->ServerStartGame();
}

// USXBoxLiveRef::execIsGameInvitePending
void USXBoxLiveRef::execIsGameInvitePending(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->IsGameInvitePending();
}

// USXBoxLiveRef::execOpenGameInviteList
void USXBoxLiveRef::execOpenGameInviteList(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(NbFriends);
    P_FINISH;
    unk_3923c0->unk_40->OpenGameInviteList(NbFriends);
}

// USXBoxLiveRef::execAddToGameInviteList
void USXBoxLiveRef::execAddToGameInviteList(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    unk_3923c0->unk_40->AddToGameInviteList(FriendIndex);
}

// USXBoxLiveRef::execSendGameInviteList
void USXBoxLiveRef::execSendGameInviteList(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->unk_40->SendGameInviteList();
}

// USXBoxLiveRef::execFriendCancelGameInvite
void USXBoxLiveRef::execFriendCancelGameInvite(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    unk_3923c0->unk_40->FriendCancelGameInvite(FriendIndex);
}

// USXBoxLiveRef::execRemoveFriend
void USXBoxLiveRef::execRemoveFriend(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    unk_3923c0->unk_40->RemoveFriend(FriendIndex);
}

// USXBoxLiveRef::execRemoveRedundantInvitation
void USXBoxLiveRef::execRemoveRedundantInvitation(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    unk_3923c0->unk_40->RemoveRedundantInvitation(Index);
}

// USXBoxLiveRef::execFriendIsOnline
void USXBoxLiveRef::execFriendIsOnline(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->FriendIsOnline(FriendIndex);
}

// USXBoxLiveRef::execFriendIsPlaying
void USXBoxLiveRef::execFriendIsPlaying(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->FriendIsPlaying(FriendIndex);
}

// USXBoxLiveRef::execFriendIsJoinable
void USXBoxLiveRef::execFriendIsJoinable(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->FriendIsJoinable(FriendIndex);
}

// USXBoxLiveRef::execFriendHasVoice
void USXBoxLiveRef::execFriendHasVoice(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->FriendHasVoice(FriendIndex);
}

// USXBoxLiveRef::execHasReceivedInviteFrom
void USXBoxLiveRef::execHasReceivedInviteFrom(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->HasReceivedInviteFrom(FriendIndex);
}

// USXBoxLiveRef::execHasSentInviteTo
void USXBoxLiveRef::execHasSentInviteTo(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->HasSentInviteTo(FriendIndex);
}

// USXBoxLiveRef::execHasReceivedRequestFrom
void USXBoxLiveRef::execHasReceivedRequestFrom(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->HasReceivedRequestFrom(FriendIndex);
}

// USXBoxLiveRef::execHasSentRequestTo
void USXBoxLiveRef::execHasSentRequestTo(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->HasSentRequestTo(FriendIndex);
}

// USXBoxLiveRef::execGetInviteCount
void USXBoxLiveRef::execGetInviteCount(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetInviteCount();
}

// USXBoxLiveRef::execRecentPlayerGetNum
void USXBoxLiveRef::execRecentPlayerGetNum(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->RecentPlayerGetNum();
}

// USXBoxLiveRef::execLadderDyn_GetPlayersCount
void USXBoxLiveRef::execLadderDyn_GetPlayersCount(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Mode);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->LadderDyn_GetPlayersCount(Mode);
}

// USXBoxLiveRef::execLadderDyn_GetPlayerFinishedGamesRatio
void USXBoxLiveRef::execLadderDyn_GetPlayerFinishedGamesRatio(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->LadderDyn_GetPlayerFinishedGamesRatio();
}

// USXBoxLiveRef::execLadderSta_GetPlayersCount
void USXBoxLiveRef::execLadderSta_GetPlayersCount(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(GameMode);
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->LadderSta_GetPlayersCount(GameMode);
}

// USXBoxLiveRef::execServerIsReachable
void USXBoxLiveRef::execServerIsReachable(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->ServerIsReachable();
}

// USXBoxLiveRef::execGetServerPublicPort
void USXBoxLiveRef::execGetServerPublicPort(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->unk_40->GetServerPort();
}

// USXBoxLiveRef::execIsLocked
void USXBoxLiveRef::execIsLocked(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = unk_3923c0->unk_40->IsLocked();
}

// USXBoxLiveRef::execMatchSetTutoratMode
void USXBoxLiveRef::execMatchSetTutoratMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bTuto);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetTutoratMode(bTuto);
}

// USXBoxLiveRef::execMatchSetAlternateMode
void USXBoxLiveRef::execMatchSetAlternateMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bAlternate);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetAlternateMode(bAlternate);
}

// USXBoxLiveRef::execMatchSetPlayerTime
void USXBoxLiveRef::execMatchSetPlayerTime(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iPlayerTime);
    P_FINISH;
    unk_3923c0->unk_40->MatchSetPlayerTime(iPlayerTime);
}
