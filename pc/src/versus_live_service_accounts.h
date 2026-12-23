// versus_live_service_accounts.h -- the online service as the account and ladder natives call it
//
// This header declares UMatchmakingSubsystem and USXBoxLiveRef for the natives in
// versus_live_service_accounts*.cpp, with the service methods that versus_matchmaking.h and
// versus_live_service_matches.h leave unidentified. Never include it beside those two.
#ifndef VERSUS_LIVE_SERVICE_ACCOUNTS_H
#define VERSUS_LIVE_SERVICE_ACCOUNTS_H

#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_unreal_script.h"
#include "versus_unreal_subsystem.h"

class USXBoxLiveRef;

// Object.GsLadderInfo: one row of a ladder; the name comes first.
struct FGsLadderInfo {
    FString Name;
    BYTE    unk_c[0x60];
};

// Engine.MatchmakingSubsystem: 0x30 bytes, 203 virtual functions. A method called by a
// USXBoxLiveRef native is named after that native (an invented name); the other slots are not
// identified.
class UMatchmakingSubsystem : public USubsystem {
public:
    virtual ~UMatchmakingSubsystem();
    virtual FString GetLobbyName(INT Index);
    virtual const TCHAR *GetServerLobbyName();
    virtual const TCHAR *GetServerPublicIP();
    virtual INT GetServerPort();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void OnlineStart();
    virtual void OnlineStop();
    virtual void Logon(INT bSilent, INT Account);
    virtual void VirtualSlot32();
    virtual void Logout(INT bSilent);
    virtual INT IsLoggedOn();
    virtual INT UsedSilentLogon();
    virtual INT GetUserCount();
    virtual FString GetUserName(INT Index);
    virtual UBOOL IsUserPasscodeNeeded(INT UserIndex);
    virtual FString GetLoggedInUserName();
    virtual void ChangePassword(INT Account, const FString &OldPassword, const FString &NewPassword);
    virtual FString GetUbiMOTD();
    virtual FString GetGameMOTD();
    virtual void VirtualSlot43();
    virtual void RemoveAccount(INT UserIndex);
    virtual INT AddAccount(const FString &Name, const FString &Password, INT bLogin);
    virtual void VirtualSlot46();
    virtual INT GetLobbyCount();
    virtual INT GetLobbyUserCount(INT Index);
    virtual void JoinLobby(INT Index);
    virtual void LeaveLobby();
    virtual void RefreshServerListOnLobby(INT iLobbyIndex);
    virtual INT MatchQuery(FString A, INT B, INT C, INT D, INT E, INT F, INT G, FString H, INT I,
                           INT J, INT K, INT L, INT M, INT N, INT O, INT P, INT Q);
    virtual INT MatchQueryGetNumMatch(INT iLobbyIndex);
    virtual FString MatchQueryGetServerName(INT A, INT B);
    virtual FString MatchQueryGetMapName(INT A, INT B);
    virtual FString MatchQueryGetMapPublicName(INT A, INT B);
    virtual INT MatchQueryGetGameMode(INT A, INT B);
    virtual INT MatchQueryGetMapAmateur(INT A, INT B);
    virtual INT MatchQueryIsLadderGame(INT A, INT B);
    virtual INT MatchQueryGetGameLevel(INT A, INT B);
    virtual INT MatchQueryGetFinishedGamesRatio(INT Index);
    virtual INT MatchQueryGetGameState(INT A, INT B);
    virtual INT MatchQueryGetTimeRemaining(INT A, INT B);
    virtual INT MatchQueryIsSpyAvailable(INT A, INT B);
    virtual INT MatchQueryIsSentryAvailable(INT A, INT B);
    virtual INT MatchQueryGetNumSlotsUsed(INT A, INT B);
    virtual INT MatchQueryGetNumSlotsFree(INT A, INT B);
    virtual INT MatchQueryGetPrivateSlotsFree(INT A, INT B);
    virtual INT MatchQueryGetPublicSlotsFree(INT A, INT B);
    virtual INT MatchQueryGetPrivateSlotsUsed(INT A, INT B);
    virtual INT MatchQueryGetPublicSlotsUsed(INT A, INT B);
    virtual INT MatchQueryGetMaxPlayers(INT A, INT B);
    virtual INT MatchQueryGetNbrPlayers(INT A, INT B);
    virtual INT MatchQueryGetbGamesInARowPlaying(INT A, INT B);
    virtual INT MatchQueryIsPunkBusterEnabled(INT A, INT B);
    virtual INT MatchQueryIsLocked(INT A, INT B);
    virtual FString MatchQueryGetCompatibilityVersion(INT Index);
    virtual FString GetCurrentVersion();
    virtual void MatchQueryJoinMatch(INT A, INT B, FString C, FString D);
    virtual void RequestServerWithIp(const FString &Ip, INT B, INT C);
    virtual void JoinMatchWithIp(INT A, FString B, FString C);
    virtual INT MatchQueryGetPing(INT Index);
    virtual UBOOL MatchQueryIsReachable(INT iMatchIndex);
    virtual void LeaveMatch();
    virtual void CreateMatch(INT A, FString B, FString C, INT D);
    virtual void MatchConnected();
    virtual void StartMatch(class AGameReplicationInfo *GRI);
    virtual void MatchFinished(class AGameReplicationInfo *GRI);
    virtual void NotifyPlayerDisconnection(class APlayerReplicationInfo *PRI);
    virtual INT GetResultsCount();
    virtual FString GetResultPlayerName(INT Index);
    virtual INT GetResultTeamInfo(INT Index, INT &PrevScore, INT &Score, INT &PrevLevel, INT &Level);
    virtual void TerminateMatch();
    virtual void UpdateMatch();
    virtual void MatchSetServerName(FString Value);
    virtual void MatchSetServerPassword(FString Value);
    virtual void MatchSetServerMaxPlayers(INT iMaxPlayers);
    virtual void MatchSetMapName(FString Value);
    virtual void MatchSetMapPublicName(FString Value);
    virtual void MatchSetMapAmateur(INT iAmateur);
    virtual void MatchSetGameMode(INT GameMode);
    virtual void MatchSetLadderGame(UBOOL bLadder);
    virtual void MatchSetbGamesInARowPlaying(UBOOL bGamesInARow);
    virtual void MatchSetGameLevel(INT GameLevel);
    virtual void MatchSetGameLevelGap(INT LevelGap);
    virtual void MatchSetGameState(INT GameState);
    virtual void VirtualSlot107();
    virtual void MatchSetSpyAvailable(UBOOL bAvailable);
    virtual void MatchSetSentryAvailable(UBOOL bAvailable);
    virtual UBOOL ServerIsReachable();
    virtual void MatchSetNbPublicSlots(INT NbSlots);
    virtual void MatchSetNbPrivateSlots(INT NbSlots);
    virtual void MatchFillPublicSlots(INT NbSlots);
    virtual void MatchFillPrivateSlots(INT NbSlots);
    virtual INT MatchGetAvailablePublicSlots();
    virtual INT MatchGetAvailablePrivateSlots();
    virtual void MatchSetTutoratMode(UBOOL bTuto);
    virtual INT MatchQueryIsTutoratMode(INT A, INT B);
    virtual void MatchSetAlternateMode(UBOOL bAlternate);
    virtual INT MatchQueryIsAlternateMode(INT A, INT B);
    virtual void VirtualSlot121();
    virtual INT MatchQueryIsDedicatedServerMode(INT A, INT B);
    virtual void MatchSetPlayerTime(INT iPlayerTime);
    virtual INT GetNbFriendsInList();
    virtual UBOOL IsGameInvitePending();
    virtual INT BlackListGetNum();
    virtual FString BlackListGetName(INT Index);
    virtual void BLIgnorePlayer(FString Value);
    virtual void BLUnIgnorePlayer(FString Value);
    virtual INT GetFriendStatus(INT Index);
    virtual INT GetFriendIDRoom(INT Index);
    virtual INT GetFriendIDLobby(INT Index);
    virtual INT GetLastIndexFriendUpdated();
    virtual void AskUBICOMWhichRoomHeIs(const FString &FriendName);
    virtual void GetGroupInfo(INT Index);
    virtual INT GetFriendLobbyIndex();
    virtual void SetJoinFromFriend(INT JoinFromFriend);
    virtual void ServerStartGame();
    virtual INT GetPlayerStatus(INT Index);
    virtual UBOOL IsFriendAlreadyInRoom(INT Index);
    virtual void SendInvitationToAFriend(INT Index);
    virtual INT GetInvitationLobbyIndex(INT InvitationIndex);
    virtual INT GetLastIndexInvitationUpdated();
    virtual void CurrentInvitationDelete();
    virtual FString GetFriendSearchedName();
    virtual INT GetInvitationSearchedIndex();
    virtual void AddRecentPlayer(const FString &Name);
    virtual void GameIsFinished();
    virtual void OpenGameInviteList(INT NbFriends);
    virtual void AddToGameInviteList(INT FriendIndex);
    virtual void SendGameInviteList();
    virtual void AnswerGameInvite(INT A, INT B, INT C, FString D);
    virtual void FriendCancelGameInvite(INT FriendIndex);
    virtual void RemoveRedundantInvitation(INT Index);
    virtual FString GetInvitePassword(INT Index);
    virtual void AnswerFriendRequest(INT Index, INT Answer);
    virtual void AddFriend(FString Value);
    virtual void RemoveFriend(INT FriendIndex);
    virtual FString GetFriendName(INT Index);
    virtual UBOOL FriendIsOnline(INT FriendIndex);
    virtual UBOOL FriendIsPlaying(INT FriendIndex);
    virtual UBOOL FriendIsJoinable(INT FriendIndex);
    virtual UBOOL FriendHasVoice(INT FriendIndex);
    virtual UBOOL HasReceivedInviteFrom(INT FriendIndex);
    virtual UBOOL HasSentInviteTo(INT FriendIndex);
    virtual UBOOL HasReceivedRequestFrom(INT FriendIndex);
    virtual UBOOL HasSentRequestTo(INT FriendIndex);
    virtual FString GetFriendGameTitle(INT Index);
    virtual void VirtualSlot169();
    virtual void PlayerKickOut(const TCHAR *Name);
    virtual void PlayerKickBan(const TCHAR *Name);
    virtual INT GetInviteCount();
    virtual FString GetInviteSenderName(INT Index);
    virtual INT RecentPlayerGetNum();
    virtual FString RecentPlayerGetName(INT Index);
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void RequestAvailableContent();
    virtual void DownloadContent(FString Value);
    virtual INT LadderDyn_GetPlayerScore(INT A, INT B);
    virtual INT LadderDyn_GetPlayerLevel(INT A, INT B);
    virtual INT LadderDyn_GetPlayersCount(INT Mode);
    virtual INT LadderDyn_GetPlayerFinishedGamesRatio();
    virtual void Ladder_SetOptions(INT Team, INT GameMode);
    virtual void LadderSta_GetPlayersInfo(TArray<FGsLadderInfo> &LadderInfos);
    virtual void LadderSta_GetNumBlockInfo(TArray<FGsLadderInfo> &LadderInfos, INT Rank, INT NbPlayers);
    virtual void LadderSta_GetPlayerBlockInfo(TArray<FGsLadderInfo> &LadderInfos, const TCHAR *Name,
                                              INT NbPlayers);
    virtual INT LadderSta_GetPlayersCount(INT GameMode);
    virtual BYTE LoadCdKeyInfo();
    virtual void ActivateCdKey(FString Value);
    virtual FString GetCdKeyGlobalId();
    virtual void AuthorizeServerCdKey();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual UBOOL IsLocked();
    virtual void LockMatch();
    virtual void UnlockMatch();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();

    BYTE           unk_28[0x4];
    USXBoxLiveRef *unk_2c; // cleared by the ListenerDestroyed native
};

// The object the natives reach the service through: only its pointer to the subsystem is known.
struct UnkType_3923C0 {
    BYTE                   unk_0[0x40];
    UMatchmakingSubsystem *unk_40;
};

extern UnkType_3923C0 *unk_3923c0;

// SBase.SXBoxLiveRef: the natives of this unit only; none of them reads a member.
class USXBoxLiveRef : public UObject {
public:
    virtual ~USXBoxLiveRef();

    DECLARE_NATIVE(execOnlineStart)
    DECLARE_NATIVE(execLogon)
    DECLARE_NATIVE(execChangePassword)
    DECLARE_NATIVE(execAddAccount)
    DECLARE_NATIVE(execMatchQueryGetServerName)
    DECLARE_NATIVE(execMatchQueryGetMapName)
    DECLARE_NATIVE(execMatchQueryGetMapPublicName)
    DECLARE_NATIVE(execRequestServerWithIp)
    DECLARE_NATIVE(execMatchSetSpyAvailable)
    DECLARE_NATIVE(execMatchSetSentryAvailable)
    DECLARE_NATIVE(execGetResultTeamInfo)
    DECLARE_NATIVE(execMatchSetLadderGame)
    DECLARE_NATIVE(execAskUBICOMWhichRoomHeIs)
    DECLARE_NATIVE(execAddRecentPlayer)
    DECLARE_NATIVE(execAnswerFriendRequest)
    DECLARE_NATIVE(execLadder_SetOptions)
    DECLARE_NATIVE(execLadderSta_GetPlayersInfo)
    DECLARE_NATIVE(execLadderSta_GetNumBlockInfo)
    DECLARE_NATIVE(execLadderSta_GetPlayerBlockInfo)
    DECLARE_NATIVE(execGetDebugString)
    DECLARE_NATIVE(execGetServerLobbyName)
    DECLARE_NATIVE(execGetServerPublicIP)
    DECLARE_NATIVE(execHandleDisconnectionAtTheEndOfTheMatch)
    DECLARE_NATIVE(execGetUserCount)
    DECLARE_NATIVE(execIsUserPasscodeNeeded)
    DECLARE_NATIVE(execRemoveAccount)
    DECLARE_NATIVE(execGetLobbyCount)
    DECLARE_NATIVE(execGetLobbyUserCount)
    DECLARE_NATIVE(execJoinLobby)
    DECLARE_NATIVE(execLeaveLobby)
    DECLARE_NATIVE(execRefreshServerListOnLobby)
    DECLARE_NATIVE(execMatchQueryGetNumMatch)
    DECLARE_NATIVE(execMatchQueryGetFinishedGamesRatio)
    DECLARE_NATIVE(execMatchQueryGetPing)
    DECLARE_NATIVE(execMatchQueryLeaveMatch)
    DECLARE_NATIVE(execMatchQueryIsReachable)
    DECLARE_NATIVE(execMatchConnected)
    DECLARE_NATIVE(execStartMatch)
    DECLARE_NATIVE(execMatchFinished)
    DECLARE_NATIVE(execNotifyPlayerDisconnection)
    DECLARE_NATIVE(execGetResultsCount)
    DECLARE_NATIVE(execTerminateMatch)
    DECLARE_NATIVE(execUpdateMatch)
    DECLARE_NATIVE(execMatchSetServerMaxPlayers)
    DECLARE_NATIVE(execMatchSetMapAmateur)
    DECLARE_NATIVE(execMatchSetGameMode)
    DECLARE_NATIVE(execMatchSetbGamesInARowPlaying)
    DECLARE_NATIVE(execMatchSetGameLevel)
    DECLARE_NATIVE(execMatchSetGameLevelGap)
    DECLARE_NATIVE(execMatchSetGameState)
    DECLARE_NATIVE(execMatchSetNbPublicSlots)
    DECLARE_NATIVE(execMatchSetNbPrivateSlots)
    DECLARE_NATIVE(execMatchFillPublicSlots)
    DECLARE_NATIVE(execMatchFillPrivateSlots)
    DECLARE_NATIVE(execMatchGetAvailablePublicSlots)
    DECLARE_NATIVE(execMatchGetAvailablePrivateSlots)
    DECLARE_NATIVE(execBlackListGetNum)
    DECLARE_NATIVE(execGetNbFriendsInList)
    DECLARE_NATIVE(execGetFriendStatus)
    DECLARE_NATIVE(execGetPlayerStatus)
    DECLARE_NATIVE(execGetFriendIDRoom)
    DECLARE_NATIVE(execGetFriendIDLobby)
    DECLARE_NATIVE(execGetGroupInfo)
    DECLARE_NATIVE(execGameIsFinished)
    DECLARE_NATIVE(execCurrentInvitationDelete)
    DECLARE_NATIVE(execGetFriendLobbyIndex)
    DECLARE_NATIVE(execGetInvitationLobbyIndex)
    DECLARE_NATIVE(execSetJoinFromFriend)
    DECLARE_NATIVE(execGetLastIndexFriendUpdated)
    DECLARE_NATIVE(execGetLastIndexInvitationUpdated)
    DECLARE_NATIVE(execIsFriendAlreadyInRoom)
    DECLARE_NATIVE(execGetInvitationSearchedIndex)
    DECLARE_NATIVE(execSendInvitationToAFriend)
    DECLARE_NATIVE(execServerStartGame)
    DECLARE_NATIVE(execIsGameInvitePending)
    DECLARE_NATIVE(execOpenGameInviteList)
    DECLARE_NATIVE(execAddToGameInviteList)
    DECLARE_NATIVE(execSendGameInviteList)
    DECLARE_NATIVE(execFriendCancelGameInvite)
    DECLARE_NATIVE(execRemoveFriend)
    DECLARE_NATIVE(execRemoveRedundantInvitation)
    DECLARE_NATIVE(execFriendIsOnline)
    DECLARE_NATIVE(execFriendIsPlaying)
    DECLARE_NATIVE(execFriendIsJoinable)
    DECLARE_NATIVE(execFriendHasVoice)
    DECLARE_NATIVE(execHasReceivedInviteFrom)
    DECLARE_NATIVE(execHasSentInviteTo)
    DECLARE_NATIVE(execHasReceivedRequestFrom)
    DECLARE_NATIVE(execHasSentRequestTo)
    DECLARE_NATIVE(execGetInviteCount)
    DECLARE_NATIVE(execRecentPlayerGetNum)
    DECLARE_NATIVE(execLadderDyn_GetPlayersCount)
    DECLARE_NATIVE(execLadderDyn_GetPlayerFinishedGamesRatio)
    DECLARE_NATIVE(execLadderSta_GetPlayersCount)
    DECLARE_NATIVE(execServerIsReachable)
    DECLARE_NATIVE(execGetServerPublicPort)
    DECLARE_NATIVE(execIsLocked)
    DECLARE_NATIVE(execMatchSetTutoratMode)
    DECLARE_NATIVE(execMatchSetAlternateMode)
    DECLARE_NATIVE(execMatchSetPlayerTime)
};

#endif // VERSUS_LIVE_SERVICE_ACCOUNTS_H
