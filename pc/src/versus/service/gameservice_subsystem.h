// gameservice_subsystem.h -- UGameServiceSubsystem, which owns the ubi.com client
//
// The includer brings TArray, FString and FUbiClient.
#ifndef VERSUS_SERVICE_GAMESERVICE_SUBSYSTEM_H
#define VERSUS_SERVICE_GAMESERVICE_SUBSYSTEM_H

#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/exec.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "ladder_info.h"
#include "gameservice_result.h"
#include "../object/object.h"

struct FFrame;
class AGameReplicationInfo;
class APlayerReplicationInfo;
class ASObjective;
class USXBoxLiveRef;
class UFunction;

class UStruct : public UObject {
public:
    UStruct *SuperStruct;
};
class UClass : public UStruct {
};

// Object, if it is of class T or of a class made from it.
template<class T> T *Cast(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->SuperStruct)
            if (C == &T::PrivateStaticClass)
                return (T *)Object;
    return 0;
}

#include "matchmaking_subsystem.h"

// UGameServiceSubsystem::ConnectResult
enum EConnectResult {
    CONNECT_NoNews = -1,
    CONNECT_Connected = 0,
    CONNECT_Failed = 1
};

// UGameServiceSubsystem::TickPhase: the client is not deleted while it runs its own Tick.
enum ETickPhase {
    TICKPHASE_InTick,
    TICKPHASE_InClient,
    TICKPHASE_Outside
};

// GameService.GameServiceSubsystem: 0xa0 bytes
class UGameServiceSubsystem : public UMatchmakingSubsystem {
public:
    UGameServiceSubsystem();
    virtual ~UGameServiceSubsystem();
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);
    virtual void Serialize(FArchive &Ar);
    virtual void Tick(FLOAT DeltaTime);
    virtual FString GetLobbyName(INT Index);
    virtual const TCHAR *GetServerPublicIP();
    virtual INT GetServerPublicPort();
    virtual void OnlineStart();
    virtual void OnlineStop();
    virtual void Logon(INT Account, INT PadIndex);
    virtual void Logout(INT bSilent);
    virtual INT IsLoggedOn();
    virtual FString GetUserName(INT Index);
    virtual UBOOL IsUserPasscodeNeeded(INT UserIndex);
    virtual FString GetLoggedInUserName();
    virtual void ChangePassword(INT Account, const FString &OldPassword,
        const FString &NewPassword);
    virtual FString GetUbiMOTD();
    virtual FString GetGameMOTD();
    virtual void SetAccountPassword(INT Index, const FString &Password);
    virtual void RemoveAccount(INT Index);
    virtual INT AddAccount(const FString &Name, const FString &Password, INT bLogin);
    virtual void SetAccountFlag(INT Index, INT bSet);
    virtual void JoinLobby(INT Index);
    virtual INT GetLobbyCount();
    virtual INT GetLobbyUserCount(INT Index);
    virtual void LeaveLobby();
    virtual INT MatchQuery(FString MapName, INT GameModes, INT LadderGame, INT LowerLevel,
                           INT UpperLevel, INT PlayerLevel, INT LobbyIndex, FString ServerName,
                           INT PunkBuster, INT bLocked, INT Ping, INT bAnyVersion, INT bFull,
                           INT bCheckBlackList, INT Tutor, INT Alternate, INT PlayerTime);
    virtual INT MatchQueryGetNumMatch(INT iLobbyIndex);
    virtual FString MatchQueryGetServerName(INT Index, INT Unused);
    virtual FString MatchQueryGetMapName(INT Index, INT Unused);
    virtual FString MatchQueryGetMapPublicName(INT Index, INT Unused);
    virtual INT MatchQueryGetGameMode(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetMapAmateur(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryIsLadderGame(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetGameLevel(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetFinishedGamesRatio(INT Index);
    virtual INT MatchQueryGetGameState(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryGetTimeRemaining(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryIsSpyAvailable(INT MatchIndex, INT LobbyIndex);
    virtual INT MatchQueryIsSentryAvailable(INT MatchIndex, INT LobbyIndex);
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
    virtual INT GetResultTeamInfo(INT Index, INT &PrevScore, INT &Score, INT &PrevLevel,
        INT &Level);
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
    virtual void MatchSetTimeRemaining(INT TimeRemaining);
    virtual void MatchSetSpyAvailable(UBOOL bAvailable);
    virtual void MatchSetSentryAvailable(UBOOL bAvailable);
    virtual UBOOL ServerIsReachable();
    virtual void MatchSetTutoratMode(UBOOL bTuto);
    virtual INT MatchQueryIsTutoratMode(INT MatchIndex, INT LobbyIndex);
    virtual void MatchSetAlternateMode(UBOOL bAlternate);
    virtual INT MatchQueryIsAlternateMode(INT MatchIndex, INT LobbyIndex);
    virtual void MatchSetDedicatedServerMode(UBOOL bDedicated);
    virtual INT MatchQueryIsDedicatedServerMode(INT MatchIndex, INT LobbyIndex);
    virtual void MatchSetPlayerTime(INT iPlayerTime);
    virtual INT GetNbFriendsInList();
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
    virtual INT GetPlayerStatus(INT Index);
    virtual UBOOL IsFriendAlreadyInRoom(INT Index);
    virtual void SendInvitationToAFriend(INT Index);
    virtual INT GetInvitationLobbyIndex(INT InvitationIndex);
    virtual INT GetLastIndexInvitationUpdated();
    virtual void CurrentInvitationDelete();
    virtual FString GetFriendSearchedName();
    virtual INT GetInvitationSearchedIndex();
    virtual void AddRecentPlayer(const FString &PlayerName);
    virtual void VirtualSlot148();
    virtual void AnswerGameInvite(INT FriendIndex, INT Answer, INT Viewport, FString Parameters);
    virtual void RemoveRedundantInvitation(INT Index);
    virtual FString GetInvitePassword(INT Index);
    virtual void AddFriend(FString Name);
    virtual void RemoveFriend(INT Index);
    virtual FString GetFriendName(INT Index);
    virtual UBOOL FriendIsOnline(INT FriendIndex);
    virtual UBOOL FriendIsPlaying(INT FriendIndex);
    virtual FString GetFriendGameTitle(INT Index);
    virtual void VirtualSlot169(INT A, INT B, FString C);
    virtual void PlayerKickOut(const TCHAR *Name);
    virtual void PlayerKickBan(const TCHAR *Name);
    virtual INT GetInviteCount();
    virtual FString GetInviteSenderName(INT Index);
    virtual INT RecentPlayerGetNum();
    virtual FString RecentPlayerGetName(INT Index);
    virtual void DownloadContent(FString ProfileName);
    virtual INT LadderDyn_GetPlayerScore(INT Team, INT GameMode);
    virtual INT LadderDyn_GetPlayerLevel(INT Team, INT GameMode);
    virtual INT LadderDyn_GetPlayersCount(INT Mode);
    virtual INT LadderDyn_GetPlayerFinishedGamesRatio();
    virtual void Ladder_SetOptions(INT Team, INT GameMode);
    virtual void LadderSta_GetPlayersInfo(TArray<FGsLadderInfo> &LadderInfos);
    virtual void LadderSta_GetNumBlockInfo(TArray<FGsLadderInfo> &LadderInfos, INT Rank,
        INT NbPlayers);
    virtual void LadderSta_GetPlayerBlockInfo(TArray<FGsLadderInfo> &LadderInfos,
        const TCHAR *Name, INT NbPlayers);
    virtual BYTE LoadCdKeyInfo();
    virtual INT LadderSta_GetPlayersCount(INT GameMode);
    virtual void ActivateCdKey(FString CdKeyId);
    virtual FString GetCdKeyGlobalId();
    virtual void AuthorizeServerCdKey();
    virtual INT GetAuthState(FString AuthIdText);
    virtual BYTE GetPlayerGlobalId(FString PlayerName, void *GlobalId);
    virtual UBOOL IsLocked();
    virtual void LockMatch();
    virtual void UnlockMatch();
    virtual void VirtualSlot202(FString A, INT B, INT C, INT D);
    virtual void VirtualSlot204(FString A, INT B, INT C, INT D);
    virtual void VirtualSlot205();

    void NotifyLogonEvent(INT Event);
    void NotifyMatchEvent(BYTE Event);
    void NotifyFriendEvent(BYTE Event);
    void NotifyStatEvent(BYTE Event);
    void NotifyOnLineEvent(BYTE Event);
    void NotifyCDKeyEvent(BYTE Event);
    void NotifyKickAck(BYTE bBan, const ANSICHAR *Name);
    void QueryLadderColumns(INT Team);
    UBOOL IsResultsTimeOver();
    void SendMatchStats(const ANSICHAR *Name);
    void AddResult(APlayerReplicationInfo *PRI, BYTE bLeft);
    void SetPlayerGadgets(APlayerReplicationInfo *PRI);
    void SendLadderStats();
    void SetLadderColumns(INT Team);
    void SendMatchResults();
    void RequestLadderScores();
    INT GetLevelBracket(INT Level);
    INT SendResults(BYTE bAborted);
    INT SendGroup(const INT *Values, INT Count, INT Kind);
    void SendSession();
    void SendObjectives();
    void SendEmptyGroup();
    INT GetSpyGadgets();
    INT GetMercGadgets();
    void AddObjectiveStats(ASObjective *Objective, TArray<INT> *Data);
    void ParseAuthId(FString Text, FAuthId *AuthId);
    FString FormatBytes(const void *Bytes, INT Count);

    FUbiClient                  *Client;
    TArray<FUbiAccount>          Accounts;
    INT                          CurrentAccount;
    // An EConnectResult. The image reads it anew for each test in Tick.
    // volatile: FUbiClient::Run sets it on the client's own thread while Tick polls it
    volatile INT                 ConnectResult;
    TArray<FRoomInfo>            Matches;
    class UPlayer               *Player;
    FString                      TravelOptions;
    FString                      NewName;
    FString                      NewPassword;
    TArray<FGameServiceResult>   Results;
    AGameReplicationInfo        *GameInfo;
    INT                          PlayerCount;
    FLOAT                        ResultsTimeout;
    // the number of the group whose answer names the session
    INT                          SessionQuery;
    INT                          TickPhase;        // ETickPhase
    BYTE                         bStopAfterTick;   // OnlineStop came while the client was busy
    BYTE                         bConnectionLost;
};

#endif
