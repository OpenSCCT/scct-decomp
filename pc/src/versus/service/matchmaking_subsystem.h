// matchmaking_subsystem.h -- UMatchmakingSubsystem, the online service as the game sees it (Versus)
#ifndef VERSUS_SERVICE_MATCHMAKING_SUBSYSTEM_H
#define VERSUS_SERVICE_MATCHMAKING_SUBSYSTEM_H

// The includer brings UObject, TArray and FString.

#include "../core/exec.h"
#include "../object/subsystem.h"
#include "../engine/running_engine.h"

struct FGsLadderInfo;
class AGameReplicationInfo;
class APlayerReplicationInfo;
class USXBoxLiveRef;

// Engine.MatchmakingSubsystem: 0x30 bytes. The class is abstract; its one implementation is
// GameService.GameServiceSubsystem, whose vtable 0x10c00270 gives the order. A method that a
// USXBoxLiveRef native calls is named after that native; the other names are invented.
class UMatchmakingSubsystem : public USubsystem, public FExec {
public:
    virtual ~UMatchmakingSubsystem();
    virtual FString GetLobbyName(INT Index);
    virtual const TCHAR *GetServerLobbyName();
    virtual const TCHAR *GetServerPublicIP();
    virtual INT GetServerPublicPort();
    virtual void SetEngine(UnkType_3923C0 *Engine);
    virtual void EngineSet();
    virtual void OnlineStart();
    virtual void OnlineStop();
    virtual void Logon(INT Account, INT PadIndex);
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
    virtual void SetAccountPassword(INT Index, const FString &Password);
    virtual void RemoveAccount(INT UserIndex);
    virtual INT AddAccount(const FString &Name, const FString &Password, INT bLogin);
    virtual void SetAccountFlag(INT Index, INT bSet);
    virtual INT GetLobbyCount();
    virtual INT GetLobbyUserCount(INT Index);
    virtual void JoinLobby(INT Index);
    virtual void LeaveLobby();
    virtual void RefreshServerListOnLobby(INT iLobbyIndex);
    virtual INT MatchQuery(FString MapName, INT GameModes, INT LadderGame, INT LowerLevel,
                           INT UpperLevel, INT PlayerLevel, INT LobbyIndex, FString ServerName,
                           INT PunkBuster, INT bLocked, INT Ping, INT bAnyVersion, INT bFull,
                           INT bCheckBlackList, INT Tutor, INT Alternate, INT PlayerTime);
    virtual INT MatchQueryGetNumMatch(INT iLobbyIndex);
    virtual FString MatchQueryGetServerName(INT MatchIndex, INT LobbyIndex);
    virtual FString MatchQueryGetMapName(INT MatchIndex, INT LobbyIndex);
    virtual FString MatchQueryGetMapPublicName(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetGameMode(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetMapAmateur(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryIsLadderGame(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetGameLevel(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetFinishedGamesRatio(INT Index);
    virtual INT MatchQueryGetGameState(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetTimeRemaining(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryIsSpyAvailable(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryIsSentryAvailable(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetNumSlotsUsed(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetNumSlotsFree(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetPrivateSlotsFree(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetPublicSlotsFree(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetPrivateSlotsUsed(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetPublicSlotsUsed(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetMaxPlayers(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetNbrPlayers(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetbGamesInARowPlaying(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryIsPunkBusterEnabled(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryIsLocked(INT MatchIndex, INT LobbyIndex);
    virtual FString MatchQueryGetCompatibilityVersion(INT Index);
    virtual FString GetCurrentVersion();
    virtual void MatchQueryJoinMatch(INT MatchIndex, INT Viewport, FString Parameters,
        FString Password);
    virtual void RequestServerWithIp(const FString &Ip, INT Port, INT Viewport);
    virtual void JoinMatchWithIp(INT Viewport, FString Parameters, FString Password);
    virtual INT MatchQueryGetPing(INT Index);
    virtual UBOOL MatchQueryIsReachable(INT iMatchIndex);
    virtual void MatchQueryLeaveMatch();
    virtual void CreateMatch(INT Viewport, FString MapName, FString Password, INT LobbyIndex);
    virtual void MatchConnected();
    virtual void StartMatch(class AGameReplicationInfo *GRI);
    virtual void MatchFinished(class AGameReplicationInfo *GRI);
    virtual void NotifyPlayerDisconnection(class APlayerReplicationInfo *PRI);
    virtual INT GetResultsCount();
    virtual FString GetResultPlayerName(INT Index);
    virtual INT GetResultTeamInfo(INT Index, INT &PrevScore, INT &Score, INT &PrevLevel, INT &Level);
    virtual void TerminateMatch();
    virtual void UpdateMatch();
    virtual void MatchSetServerName(FString ServerName);
    virtual void MatchSetServerPassword(FString GameServerPassword);
    virtual void MatchSetServerMaxPlayers(INT iMaxPlayers);
    virtual void MatchSetMapName(FString MapName);
    virtual void MatchSetMapPublicName(FString PublicName);
    virtual void MatchSetMapAmateur(INT iAmateur);
    virtual void MatchSetGameMode(INT GameMode);
    virtual void MatchSetLadderGame(UBOOL bLadder);
    virtual void MatchSetbGamesInARowPlaying(UBOOL bGamesInARow);
    virtual void MatchSetGameLevel(INT GameLevel);
    virtual void MatchSetGameLevelGap(INT LevelGap);
    virtual void MatchSetGameState(INT GameState);
    virtual void MatchSetTimeRemaining(INT TimeRemaining);  // slot 107, invented name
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
    virtual INT MatchQueryIsTutoratMode(INT MatchIndex, INT LobbyIndex);
    virtual void MatchSetAlternateMode(UBOOL bAlternate);
    virtual INT MatchQueryIsAlternateMode(INT MatchIndex, INT LobbyIndex);
    virtual void MatchSetDedicatedServerMode(UBOOL bDedicated);  // slot 121, invented name
    virtual INT MatchQueryIsDedicatedServerMode(INT MatchIndex, INT LobbyIndex);
    virtual void MatchSetPlayerTime(INT iPlayerTime);
    virtual INT GetNbFriendsInList();
    virtual UBOOL IsGameInvitePending();
    virtual INT BlackListGetNum();
    virtual FString BlackListGetName(INT Index);
    virtual void BLIgnorePlayer(FString PlayerName);
    virtual void BLUnIgnorePlayer(FString PlayerName);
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
    virtual void AnswerGameInvite(INT FriendIndex, INT Answer, INT Viewport, FString Parameters);
    virtual void FriendCancelGameInvite(INT FriendIndex);
    virtual void RemoveRedundantInvitation(INT Index);
    virtual FString GetInvitePassword(INT Index);
    virtual void AnswerFriendRequest(INT Index, INT Answer);
    virtual void AddFriend(FString PlayerName);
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
    virtual void VirtualSlot169(INT A, INT B, FString C);
    virtual void PlayerKickOut(const TCHAR *Name);
    virtual void PlayerKickBan(const TCHAR *Name);
    virtual INT GetInviteCount();
    virtual FString GetInviteSenderName(INT Index);
    virtual INT RecentPlayerGetNum();
    virtual FString RecentPlayerGetName(INT Index);
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void RequestAvailableContent();
    virtual void DownloadContent(FString ProfileName);
    virtual INT LadderDyn_GetPlayerScore(INT Team, INT Mode);
    virtual INT LadderDyn_GetPlayerLevel(INT Team, INT Mode);
    virtual INT LadderDyn_GetPlayersCount(INT Mode);
    virtual INT LadderDyn_GetPlayerFinishedGamesRatio();
    virtual void Ladder_SetOptions(INT Team, INT GameMode);
    virtual void LadderSta_GetPlayersInfo(TArray<FGsLadderInfo> &LadderInfos);
    virtual void LadderSta_GetNumBlockInfo(TArray<FGsLadderInfo> &LadderInfos, INT Rank, INT NbPlayers);
    virtual void LadderSta_GetPlayerBlockInfo(TArray<FGsLadderInfo> &LadderInfos, const TCHAR *Name,
                                              INT NbPlayers);
    virtual INT LadderSta_GetPlayersCount(INT GameMode);
    virtual BYTE LoadCdKeyInfo();
    virtual void ActivateCdKey(FString CdKeyId);
    virtual FString GetCdKeyGlobalId();
    virtual void AuthorizeServerCdKey();
    virtual INT GetAuthState(FString AuthIdText);
    virtual BYTE GetPlayerGlobalId(FString PlayerName, void *GlobalId);
    virtual UBOOL IsLocked();
    virtual void LockMatch();
    virtual void UnlockMatch();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202(FString A, INT B, INT C, INT D);
    virtual void VirtualSlot203(INT A, INT B);
    virtual void VirtualSlot204(FString A, INT B, INT C, INT D);
    virtual void VirtualSlot205();

    static UClass PrivateStaticClass;

    USXBoxLiveRef *Listener;                // 0x2c, set by OnlineStart; ListenerDestroyed clears it
};

#endif
