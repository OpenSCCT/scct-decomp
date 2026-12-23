// live_service_accounts.cpp -- USXBoxLiveRef natives for accounts, servers and ladders
//
// Each native reads its parameters and calls one method of the matchmaking subsystem.
#include "../build.h"
#include "../core/containers.h"
#include "../script/script_frame.h"
#include "live_service.h"

// USXBoxLiveRef::execOnlineStart: also makes this object the service's listener
void USXBoxLiveRef::execOnlineStart(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->Listener = this;
    unk_3923c0->Matchmaking->OnlineStart();
}

// USXBoxLiveRef::execLogon
void USXBoxLiveRef::execLogon(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(UserIndex);
    P_GET_INT(PadIndex);
    P_FINISH;
    unk_3923c0->Matchmaking->Logon(UserIndex, PadIndex);
}

// USXBoxLiveRef::execChangePassword
void USXBoxLiveRef::execChangePassword(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Account);
    P_GET_STR(OldPassword);
    P_GET_STR(NewPassword);
    P_FINISH;
    unk_3923c0->Matchmaking->ChangePassword(Account, OldPassword, NewPassword);
}

// USXBoxLiveRef::execAddAccount
void USXBoxLiveRef::execAddAccount(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Name);
    P_GET_STR(Password);
    P_GET_INT(bLogin);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->AddAccount(Name, Password, bLogin);
}

// USXBoxLiveRef::execMatchQueryGetServerName
void USXBoxLiveRef::execMatchQueryGetServerName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->MatchQueryGetServerName(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetMapName
void USXBoxLiveRef::execMatchQueryGetMapName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->MatchQueryGetMapName(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execMatchQueryGetMapPublicName
void USXBoxLiveRef::execMatchQueryGetMapPublicName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(MatchIndex);
    P_GET_INT(LobbyIndex);
    P_FINISH;
    *(FString *)Result =
        unk_3923c0->Matchmaking->MatchQueryGetMapPublicName(MatchIndex, LobbyIndex);
}

// USXBoxLiveRef::execRequestServerWithIp
void USXBoxLiveRef::execRequestServerWithIp(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(IpAddress);
    P_GET_INT(Port);
    P_GET_INT(Viewport);
    P_FINISH;
    unk_3923c0->Matchmaking->RequestServerWithIp(IpAddress, Port, Viewport);
}

// USXBoxLiveRef::execMatchSetSpyAvailable
void USXBoxLiveRef::execMatchSetSpyAvailable(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bAvailable);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetSpyAvailable(bAvailable != 0);
}

// USXBoxLiveRef::execMatchSetSentryAvailable
void USXBoxLiveRef::execMatchSetSentryAvailable(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bAvailable);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetSentryAvailable(bAvailable != 0);
}

// USXBoxLiveRef::execMatchSetLadderGame
void USXBoxLiveRef::execMatchSetLadderGame(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bLadder);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetLadderGame(bLadder != 0);
}

// USXBoxLiveRef::execAskUBICOMWhichRoomHeIs
void USXBoxLiveRef::execAskUBICOMWhichRoomHeIs(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(FriendName);
    P_FINISH;
    unk_3923c0->Matchmaking->AskUBICOMWhichRoomHeIs(FriendName);
}

// USXBoxLiveRef::execAddRecentPlayer
void USXBoxLiveRef::execAddRecentPlayer(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Name);
    P_FINISH;
    unk_3923c0->Matchmaking->AddRecentPlayer(Name);
}

// USXBoxLiveRef::execAnswerFriendRequest
void USXBoxLiveRef::execAnswerFriendRequest(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(FriendIndex);
    P_GET_INT(Answer);
    P_FINISH;
    unk_3923c0->Matchmaking->AnswerFriendRequest(FriendIndex, Answer);
}

// USXBoxLiveRef::execLadder_SetOptions
void USXBoxLiveRef::execLadder_SetOptions(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Team);
    P_GET_INT(GameMode);
    P_FINISH;
    unk_3923c0->Matchmaking->Ladder_SetOptions(Team, GameMode);
}
