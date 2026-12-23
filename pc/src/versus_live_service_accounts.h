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
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void OnlineStart();
    virtual void OnlineStop();
    virtual void Logon(INT bSilent, INT Account);
    virtual void VirtualSlot32();
    virtual void Logout(INT bSilent);
    virtual INT IsLoggedOn();
    virtual INT UsedSilentLogon();
    virtual void VirtualSlot36();
    virtual FString GetUserName(INT Index);
    virtual void VirtualSlot38();
    virtual FString GetLoggedInUserName();
    virtual void ChangePassword(INT Account, const FString &OldPassword, const FString &NewPassword);
    virtual FString GetUbiMOTD();
    virtual FString GetGameMOTD();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual INT AddAccount(const FString &Name, const FString &Password, INT bLogin);
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual INT MatchQuery(FString A, INT B, INT C, INT D, INT E, INT F, INT G, FString H, INT I,
                           INT J, INT K, INT L, INT M, INT N, INT O, INT P, INT Q);
    virtual void VirtualSlot53();
    virtual FString MatchQueryGetServerName(INT A, INT B);
    virtual FString MatchQueryGetMapName(INT A, INT B);
    virtual FString MatchQueryGetMapPublicName(INT A, INT B);
    virtual INT MatchQueryGetGameMode(INT A, INT B);
    virtual INT MatchQueryGetMapAmateur(INT A, INT B);
    virtual INT MatchQueryIsLadderGame(INT A, INT B);
    virtual INT MatchQueryGetGameLevel(INT A, INT B);
    virtual void VirtualSlot61();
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
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void CreateMatch(INT A, FString B, FString C, INT D);
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual FString GetResultPlayerName(INT Index);
    virtual INT GetResultTeamInfo(INT Index, INT &PrevScore, INT &Score, INT &PrevLevel, INT &Level);
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void MatchSetServerName(FString Value);
    virtual void MatchSetServerPassword(FString Value);
    virtual void VirtualSlot97();
    virtual void MatchSetMapName(FString Value);
    virtual void MatchSetMapPublicName(FString Value);
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void MatchSetLadderGame(UBOOL bLadder);
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void MatchSetSpyAvailable(UBOOL bAvailable);
    virtual void MatchSetSentryAvailable(UBOOL bAvailable);
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual INT MatchQueryIsTutoratMode(INT A, INT B);
    virtual void VirtualSlot119();
    virtual INT MatchQueryIsAlternateMode(INT A, INT B);
    virtual void VirtualSlot121();
    virtual INT MatchQueryIsDedicatedServerMode(INT A, INT B);
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual FString BlackListGetName(INT Index);
    virtual void BLIgnorePlayer(FString Value);
    virtual void BLUnIgnorePlayer(FString Value);
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void AskUBICOMWhichRoomHeIs(const FString &FriendName);
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual FString GetFriendSearchedName();
    virtual void VirtualSlot146();
    virtual void AddRecentPlayer(const FString &Name);
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void AnswerGameInvite(INT A, INT B, INT C, FString D);
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual FString GetInvitePassword(INT Index);
    virtual void AnswerFriendRequest(INT Index, INT Answer);
    virtual void AddFriend(FString Value);
    virtual void VirtualSlot158();
    virtual FString GetFriendName(INT Index);
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual FString GetFriendGameTitle(INT Index);
    virtual void VirtualSlot169();
    virtual void PlayerKickOut(const TCHAR *Name);
    virtual void PlayerKickBan(const TCHAR *Name);
    virtual void VirtualSlot172();
    virtual FString GetInviteSenderName(INT Index);
    virtual void VirtualSlot174();
    virtual FString RecentPlayerGetName(INT Index);
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void RequestAvailableContent();
    virtual void DownloadContent(FString Value);
    virtual INT LadderDyn_GetPlayerScore(INT A, INT B);
    virtual INT LadderDyn_GetPlayerLevel(INT A, INT B);
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void Ladder_SetOptions(INT Team, INT GameMode);
    virtual void LadderSta_GetPlayersInfo(TArray<FGsLadderInfo> &LadderInfos);
    virtual void LadderSta_GetNumBlockInfo(TArray<FGsLadderInfo> &LadderInfos, INT Rank, INT NbPlayers);
    virtual void LadderSta_GetPlayerBlockInfo(TArray<FGsLadderInfo> &LadderInfos, const TCHAR *Name,
                                              INT NbPlayers);
    virtual void VirtualSlot188();
    virtual BYTE LoadCdKeyInfo();
    virtual void ActivateCdKey(FString Value);
    virtual FString GetCdKeyGlobalId();
    virtual void AuthorizeServerCdKey();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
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
};

#endif // VERSUS_LIVE_SERVICE_ACCOUNTS_H
