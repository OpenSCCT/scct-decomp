// live_service_matches.cpp -- USXBoxLiveRef natives for matches, invitations and accounts
//
// Each native reads its parameters; most then call one method of the matchmaking subsystem.
#include "../build.h"
#include "../core/containers.h"
#include "../script/script_frame.h"
#include "live_service.h"

// USXBoxLiveRef::execGetLoggedInUserName
void USXBoxLiveRef::execGetLoggedInUserName(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetLoggedInUserName();
}

// USXBoxLiveRef::execMatchQueryJoinMatch
void USXBoxLiveRef::execMatchQueryJoinMatch(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_GET_INT(Viewport);
    P_GET_STR(Parameters);
    P_GET_STR(GameServerPassword);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchQueryJoinMatch(Index, Viewport, Parameters, GameServerPassword);
}

// USXBoxLiveRef::execJoinMatchWithIp
void USXBoxLiveRef::execJoinMatchWithIp(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Viewport);
    P_GET_STR(Parameters);
    P_GET_STR(GameServerPassword);
    P_FINISH;
    unk_3923c0->Matchmaking->JoinMatchWithIp(Viewport, Parameters, GameServerPassword);
}

// USXBoxLiveRef::execGetCurrentVersion
void USXBoxLiveRef::execGetCurrentVersion(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetCurrentVersion();
}

// USXBoxLiveRef::execGetCdKeyGlobalId
void USXBoxLiveRef::execGetCdKeyGlobalId(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetCdKeyGlobalId();
}

// USXBoxLiveRef::execCreateMatch
void USXBoxLiveRef::execCreateMatch(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Viewport);
    P_GET_STR(MapName);
    P_GET_STR(GameServerPassword);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    unk_3923c0->Matchmaking->CreateMatch(Viewport, MapName, GameServerPassword, LobbyIndex);
}

// USXBoxLiveRef::execGetFriendSearchedName
void USXBoxLiveRef::execGetFriendSearchedName(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetFriendSearchedName();
}

// USXBoxLiveRef::execAnswerGameInvite
void USXBoxLiveRef::execAnswerGameInvite(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_GET_INT(Answer);
    P_GET_INT(Viewport);
    P_GET_STR(Parameters);
    P_FINISH;
    unk_3923c0->Matchmaking->AnswerGameInvite(FriendIndex, Answer, Viewport, Parameters);
}

// USXBoxLiveRef::execJoinAcceptedGameInvite: reads its parameters and does nothing with them
void USXBoxLiveRef::execJoinAcceptedGameInvite(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Viewport);
    P_GET_STR(Parameters);
    P_FINISH;
}

// USXBoxLiveRef::execFriendJoinMatch: reads its parameters and does nothing with them
void USXBoxLiveRef::execFriendJoinMatch(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_GET_INT(Viewport);
    P_GET_STR(Parameters);
    P_FINISH;
}

// USXBoxLiveRef::execPlayerSendFeedback: reads its parameters and does nothing with them
void USXBoxLiveRef::execPlayerSendFeedback(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(PlayerName);
    P_GET_INT(IdLow);
    P_GET_INT(IdHigh);
    P_GET_INT(Feedback);
    P_FINISH;
}

// USXBoxLiveRef::execPlayerKickOut
void USXBoxLiveRef::execPlayerKickOut(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Name);
    P_FINISH;
    unk_3923c0->Matchmaking->PlayerKickOut(*Name);
}

// USXBoxLiveRef::execPlayerKickBan
void USXBoxLiveRef::execPlayerKickBan(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Name);
    P_FINISH;
    unk_3923c0->Matchmaking->PlayerKickBan(*Name);
}

// USXBoxLiveRef::execGetUbiMOTD
void USXBoxLiveRef::execGetUbiMOTD(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetUbiMOTD();
}

// USXBoxLiveRef::execGetGameMOTD
void USXBoxLiveRef::execGetGameMOTD(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetGameMOTD();
}

// USXBoxLiveRef::execOnlineStop
void USXBoxLiveRef::execOnlineStop(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->OnlineStop();
}

// USXBoxLiveRef::execLogout
void USXBoxLiveRef::execLogout(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->Logout(0);
}

// USXBoxLiveRef::execSilentLogout
void USXBoxLiveRef::execSilentLogout(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->Logout(1);
}

// USXBoxLiveRef::execIsLoggedOn
void USXBoxLiveRef::execIsLoggedOn(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->IsLoggedOn();
}

// USXBoxLiveRef::execUsedSilentLogon
void USXBoxLiveRef::execUsedSilentLogon(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->UsedSilentLogon();
}

// USXBoxLiveRef::execIPJoinGetServerMapname
void USXBoxLiveRef::execIPJoinGetServerMapname(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = GKnownMapName;
}

// USXBoxLiveRef::execIPJoinGetServerName
void USXBoxLiveRef::execIPJoinGetServerName(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = GKnownServerName;
}

// USXBoxLiveRef::execLoadCdKeyInfo
void USXBoxLiveRef::execLoadCdKeyInfo(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->LoadCdKeyInfo();
}

// USXBoxLiveRef::execAuthorizeServerCdKey
void USXBoxLiveRef::execAuthorizeServerCdKey(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->AuthorizeServerCdKey();
}

// USXBoxLiveRef::execRequestAvailableContent
void USXBoxLiveRef::execRequestAvailableContent(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->RequestAvailableContent();
}

// USXBoxLiveRef::execMuteListAdd: reads its parameters and does nothing with them
void USXBoxLiveRef::execMuteListAdd(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(IdLow);
    P_GET_INT(IdHigh);
    P_GET_INT(Flags);
    P_FINISH;
}

// USXBoxLiveRef::execListenerDestroyed
void USXBoxLiveRef::execListenerDestroyed(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->Listener = 0;
}

// USXBoxLiveRef::execLockMatch
void USXBoxLiveRef::execLockMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->LockMatch();
}

// USXBoxLiveRef::execUnlockMatch
void USXBoxLiveRef::execUnlockMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->UnlockMatch();
}

// USXBoxLiveRef::execMatchQuery: asks for matches with a time limit below 7200, and again with
// none when that finds nothing
void USXBoxLiveRef::execMatchQuery(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(MapName);
    P_GET_INT(GameMode);
    P_GET_INT(LadderGame);
    P_GET_INT(LowerLevel);
    P_GET_INT(UpperLevel);
    P_GET_INT(PlayerLevel);
    P_GET_INT(LobbyIndex);
    P_GET_STR(ServerName);
    P_GET_INT(Alternate);
    P_GET_INT(Tutor);
    P_GET_INT(Ping);
    P_GET_INT(Switches);
    P_GET_INT(PlayerTime);
    P_FINISH;
    INT Count;
    if (PlayerTime >= 7200
        || (Count = unk_3923c0->Matchmaking->MatchQuery(MapName, GameMode, LadderGame,
            LowerLevel, UpperLevel, PlayerLevel, LobbyIndex, ServerName, 0, (Switches & 8) > 0,
            Ping, (Switches & 1) > 0, (Switches & 2) > 0, (Switches & 4) > 0, Tutor, Alternate,
            PlayerTime)) <= 0) {
        Count = unk_3923c0->Matchmaking->MatchQuery(MapName, GameMode, LadderGame,
            LowerLevel, UpperLevel, PlayerLevel, LobbyIndex, ServerName, 0, (Switches & 8) > 0,
            Ping, (Switches & 1) > 0, (Switches & 2) > 0, (Switches & 4) > 0, Tutor, Alternate, -1);
    }
    *(INT *)Result = Count;
}
