// sxbox_live_ref.h -- USXBoxLiveRef, the script's access to the online service (Versus)
#ifndef VERSUS_SERVICE_SXBOX_LIVE_REF_H
#define VERSUS_SERVICE_SXBOX_LIVE_REF_H

// The includer brings UObject, TArrayNoInit, FStringNoInit and DECLARE_NATIVE.

#include "ladder_info.h"
#include "../script/script_delegate.h"
#include "../core/string_no_init.h"

#ifndef DECLARE_NATIVE
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, void *const Result);
#endif

struct FFrame;
class ASPlayerController;

// SBase.SXBoxLiveRef: 0xb8 bytes, 22 virtual functions. The member names are the script's.
class USXBoxLiveRef : public UObject {
public:
    virtual ~USXBoxLiveRef();

    ASPlayerController         *Player;                     // 0x28
    INT                         IndexAccount;
    INT                         IndexFriend;                // 0x30
    UBOOL                       ingame;
    INT                         StatPlayers;
    INT                         StatTeams;
    INT                         StatTimeFrame;              // 0x40
    FStringNoInit               LostXBLiveConnection;       // 0x44
    FStringNoInit               ConnectionLost;             // 0x50
    TArrayNoInit<FGsLadderInfo> LadderInfos;                // 0x5c
    FScriptDelegate             __OnOnLineEvent__Delegate;  // 0x68
    FScriptDelegate             __OnLogonEvent__Delegate;
    FScriptDelegate             __OnMatchEvent__Delegate;
    FScriptDelegate             __OnFriendEvent__Delegate;
    FScriptDelegate             __OnFeedbackEvent__Delegate;
    FScriptDelegate             __OnContentEvent__Delegate; // 0x90
    FScriptDelegate             __OnStatEvent__Delegate;
    FScriptDelegate             __OnXBErrorEvent__Delegate;
    FScriptDelegate             __OnNicknameEvent__Delegate;
    FScriptDelegate             __OnCDKeyEvent__Delegate;   // 0xb0

    static UClass PrivateStaticClass;

    void eventLogonEvent(BYTE EventType);
    void eventMatchEvent(BYTE EventType);
    void eventFriendEvent(BYTE EventType);
    void eventStatEvent(BYTE EventType);
    UBOOL delegateOnOnLineEvent(BYTE EventType);
    UBOOL delegateOnCDKeyEvent(BYTE EventType);
    void eventOnlineKickAck(UBOOL _ban, const FString &_playerName);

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
    DECLARE_NATIVE(execGetLoggedInUserName)
    DECLARE_NATIVE(execMatchQueryJoinMatch)
    DECLARE_NATIVE(execJoinMatchWithIp)
    DECLARE_NATIVE(execGetCurrentVersion)
    DECLARE_NATIVE(execGetCdKeyGlobalId)
    DECLARE_NATIVE(execCreateMatch)
    DECLARE_NATIVE(execGetFriendSearchedName)
    DECLARE_NATIVE(execAnswerGameInvite)
    DECLARE_NATIVE(execJoinAcceptedGameInvite)
    DECLARE_NATIVE(execFriendJoinMatch)
    DECLARE_NATIVE(execPlayerSendFeedback)
    DECLARE_NATIVE(execPlayerKickOut)
    DECLARE_NATIVE(execPlayerKickBan)
    DECLARE_NATIVE(execGetUbiMOTD)
    DECLARE_NATIVE(execGetGameMOTD)
    DECLARE_NATIVE(execOnlineStop)
    DECLARE_NATIVE(execLogout)
    DECLARE_NATIVE(execSilentLogout)
    DECLARE_NATIVE(execIsLoggedOn)
    DECLARE_NATIVE(execUsedSilentLogon)
    DECLARE_NATIVE(execIPJoinGetServerMapname)
    DECLARE_NATIVE(execIPJoinGetServerName)
    DECLARE_NATIVE(execLoadCdKeyInfo)
    DECLARE_NATIVE(execAuthorizeServerCdKey)
    DECLARE_NATIVE(execRequestAvailableContent)
    DECLARE_NATIVE(execMuteListAdd)
    DECLARE_NATIVE(execListenerDestroyed)
    DECLARE_NATIVE(execLockMatch)
    DECLARE_NATIVE(execUnlockMatch)
    DECLARE_NATIVE(execMatchQuery)
    DECLARE_NATIVE(execGetUserName)
    DECLARE_NATIVE(execGetLobbyName)
    DECLARE_NATIVE(execMatchQueryGetMapAmateur)
    DECLARE_NATIVE(execMatchQueryGetGameMode)
    DECLARE_NATIVE(execMatchQueryIsLadderGame)
    DECLARE_NATIVE(execMatchQueryGetGameLevel)
    DECLARE_NATIVE(execMatchQueryGetGameState)
    DECLARE_NATIVE(execMatchQueryGetTimeRemaining)
    DECLARE_NATIVE(execMatchQueryIsSpyAvailable)
    DECLARE_NATIVE(execMatchQueryIsSentryAvailable)
    DECLARE_NATIVE(execMatchQueryGetNumSlotsUsed)
    DECLARE_NATIVE(execMatchQueryGetMaxPlayers)
    DECLARE_NATIVE(execMatchQueryGetNbrPlayers)
    DECLARE_NATIVE(execMatchQueryGetbGamesInARowPlaying)
    DECLARE_NATIVE(execMatchQueryGetNumSlotsFree)
    DECLARE_NATIVE(execMatchQueryGetPrivateSlotsFree)
    DECLARE_NATIVE(execMatchQueryGetPublicSlotsFree)
    DECLARE_NATIVE(execMatchQueryGetPrivateSlotsUsed)
    DECLARE_NATIVE(execMatchQueryGetPublicSlotsUsed)
    DECLARE_NATIVE(execMatchQueryIsPunkBusterEnabled)
    DECLARE_NATIVE(execMatchQueryIsLocked)
    DECLARE_NATIVE(execMatchQueryGetCompatibilityVersion)
    DECLARE_NATIVE(execActivateCdKey)
    DECLARE_NATIVE(execGetResultPlayerName)
    DECLARE_NATIVE(execMatchSetServerName)
    DECLARE_NATIVE(execMatchSetServerPassword)
    DECLARE_NATIVE(execMatchSetMapName)
    DECLARE_NATIVE(execMatchSetMapPublicName)
    DECLARE_NATIVE(execBlackListGetName)
    DECLARE_NATIVE(execBLIgnorePlayer)
    DECLARE_NATIVE(execBLUnIgnorePlayer)
    DECLARE_NATIVE(execAddFriend)
    DECLARE_NATIVE(execGetFriendName)
    DECLARE_NATIVE(execGetInvitePassword)
    DECLARE_NATIVE(execGetFriendGameTitle)
    DECLARE_NATIVE(execGetInviteSenderName)
    DECLARE_NATIVE(execRecentPlayerGetName)
    DECLARE_NATIVE(execDownloadContent)
    DECLARE_NATIVE(execLadderDyn_GetPlayerScore)
    DECLARE_NATIVE(execLadderDyn_GetPlayerLevel)
    DECLARE_NATIVE(execMatchQueryIsTutoratMode)
    DECLARE_NATIVE(execMatchQueryIsAlternateMode)
    DECLARE_NATIVE(execMatchQueryIsDedicatedServerMode)
    DECLARE_NATIVE(execMuteListCheck)
};

#endif
