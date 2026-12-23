// versus_gameservice_subsystem.h -- UGameServiceSubsystem, which owns the ubi.com client
//
// The includer brings TArray, FString and FUbiClient.
#ifndef VERSUS_GAMESERVICE_SUBSYSTEM_H
#define VERSUS_GAMESERVICE_SUBSYSTEM_H

#include "unreal_types.h"
#include "versus_core_unknown.h"
#include "versus_core_exec.h"
#include "versus_core_archive.h"
#include "versus_core_names.h"
#include "versus_ladder_info.h"
#include "versus_gameservice_result.h"

struct FFrame;
class AGameReplicationInfo;
class APlayerReplicationInfo;
class ASObjective;
class USXBoxLiveRef;
class UFunction;

// Core.Object: 0x28 bytes, 22 virtual functions
class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
    virtual void ProcessDelegate(FName DelegateName, void *Delegate, void *Parms, void *Result);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    INT           Index;
    BYTE          unk_8[0x18];
    FName         Name;
    class UClass *Class;

    UFunction *FindFunctionChecked(FName InName, INT Global);
};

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

#include "versus_matchmaking_subsystem.h"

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
    virtual void Logon(INT Account, INT B);
    virtual void Logout(INT bSilent);
    virtual FString GetUserName(INT Index);
    virtual FString GetLoggedInUserName();
    virtual void ChangePassword(INT Account, const FString &OldPassword, const FString &NewPassword);
    virtual FString GetUbiMOTD();
    virtual FString GetGameMOTD();
    virtual void SetAccountPassword(INT Index, const FString &Password);
    virtual void RemoveAccount(INT Index);
    virtual INT AddAccount(const FString &Name, const FString &Password, INT bLogin);
    virtual void SetAccountFlag(INT Index, INT bSet);
    virtual void JoinLobby(INT Index);
    virtual void LeaveLobby();
    virtual INT MatchQuery(FString MapName, INT GameModes, INT LadderGame, INT LowerLevel,
                           INT UpperLevel, INT PlayerLevel, INT LobbyIndex, FString ServerName,
                           INT Private, INT unk_1, INT unk_2, INT bAnyVersion, INT bFull,
                           INT bCheckBlackList, INT Alternate, INT Tutor, INT PlayerTime);
    virtual FString MatchQueryGetServerName(INT Index, INT Unused);
    virtual FString MatchQueryGetMapName(INT Index, INT Unused);
    virtual FString MatchQueryGetMapPublicName(INT Index, INT Unused);
    virtual FString MatchQueryGetCompatibilityVersion(INT Index);
    virtual FString GetCurrentVersion();
    virtual void MatchQueryJoinMatch(INT A, INT B, FString C, FString D);
    virtual void RequestServerWithIp(const FString &Ip, INT Port, INT Viewport);
    virtual void JoinMatchWithIp(INT A, FString B, FString C);
    virtual void MatchQueryLeaveMatch();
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
    virtual void MatchSetMapName(FString Value);
    virtual void MatchSetMapPublicName(FString Value);
    virtual FString BlackListGetName(INT Index);
    virtual void BLIgnorePlayer(FString Value);
    virtual void BLUnIgnorePlayer(FString Value);
    virtual void AskUBICOMWhichRoomHeIs(const FString &FriendName);
    virtual void GetGroupInfo(INT Index);
    virtual INT GetFriendLobbyIndex();
    virtual UBOOL IsFriendAlreadyInRoom(INT Index);
    virtual void SendInvitationToAFriend(INT Index);
    virtual INT GetInvitationLobbyIndex(INT InvitationIndex);
    virtual void CurrentInvitationDelete();
    virtual FString GetFriendSearchedName();
    virtual void AddRecentPlayer(const FString &PlayerName);
    virtual void VirtualSlot148();
    virtual void AnswerGameInvite(INT A, INT B, INT C, FString D);
    virtual void RemoveRedundantInvitation(INT Index);
    virtual FString GetInvitePassword(INT Index);
    virtual void AddFriend(FString Name);
    virtual void RemoveFriend(INT Index);
    virtual FString GetFriendName(INT Index);
    virtual FString GetFriendGameTitle(INT Index);
    virtual void VirtualSlot169(INT A, INT B, FString C);
    virtual void PlayerKickOut(const TCHAR *Name);
    virtual void PlayerKickBan(const TCHAR *Name);
    virtual FString GetInviteSenderName(INT Index);
    virtual FString RecentPlayerGetName(INT Index);
    virtual void DownloadContent(FString Value);
    virtual void LadderSta_GetPlayersInfo(TArray<FGsLadderInfo> &LadderInfos);
    virtual void LadderSta_GetNumBlockInfo(TArray<FGsLadderInfo> &LadderInfos, INT Rank, INT NbPlayers);
    virtual void LadderSta_GetPlayerBlockInfo(TArray<FGsLadderInfo> &LadderInfos, const TCHAR *Name, INT NbPlayers);
    virtual BYTE LoadCdKeyInfo();
    virtual void ActivateCdKey(FString Value);
    virtual FString GetCdKeyGlobalId();
    virtual void AuthorizeServerCdKey();
    virtual INT GetAuthState(FString AuthIdText);
    virtual BYTE GetPlayerGlobalId(FString PlayerName, void *GlobalId);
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
    // -1 nothing new, 0 connected, 1 no server answered. The image reads it anew for each test in Tick.
    // volatile: FUbiClient::Run sets it on the client's own thread while Tick polls it
    volatile INT                 unk_44;
    TArray<FRoomInfo>            Matches;
    class UPlayer               *Player;
    FString                      TravelOptions;
    FString                      NewName;
    FString                      NewPassword;
    TArray<FGameServiceResult>   Results;
    AGameReplicationInfo        *GameInfo;
    INT                          PlayerCount;
    FLOAT                        ResultsTimeout;
    INT                          unk_94;
    INT                          unk_98;
    BYTE                         unk_9c;
    BYTE                         unk_9d;
};

#endif
