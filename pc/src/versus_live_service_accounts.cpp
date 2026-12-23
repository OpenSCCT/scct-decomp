// versus_live_service_accounts.cpp -- USXBoxLiveRef natives for accounts, servers and ladders
//
// Each native reads its parameters and calls one method of the matchmaking subsystem.
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_script.h"
#include "versus_live_service.h"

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
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    unk_3923c0->Matchmaking->Logon(A, B);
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
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->MatchQueryGetServerName(A, B);
}

// USXBoxLiveRef::execMatchQueryGetMapName
void USXBoxLiveRef::execMatchQueryGetMapName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->MatchQueryGetMapName(A, B);
}

// USXBoxLiveRef::execMatchQueryGetMapPublicName
void USXBoxLiveRef::execMatchQueryGetMapPublicName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->MatchQueryGetMapPublicName(A, B);
}

// USXBoxLiveRef::execRequestServerWithIp
void USXBoxLiveRef::execRequestServerWithIp(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Ip);
    P_GET_INT(B);
    P_GET_INT(C);
    P_FINISH;
    unk_3923c0->Matchmaking->RequestServerWithIp(Ip, B, C);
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
    P_GET_INT(Index);
    P_GET_INT(Answer);
    P_FINISH;
    unk_3923c0->Matchmaking->AnswerFriendRequest(Index, Answer);
}

// USXBoxLiveRef::execLadder_SetOptions
void USXBoxLiveRef::execLadder_SetOptions(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Team);
    P_GET_INT(GameMode);
    P_FINISH;
    unk_3923c0->Matchmaking->Ladder_SetOptions(Team, GameMode);
}
