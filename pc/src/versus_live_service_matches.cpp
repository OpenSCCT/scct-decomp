// versus_live_service_matches.cpp -- USXBoxLiveRef natives for matches, invitations and accounts
//
// Each native reads its parameters; most then call one method of the matchmaking subsystem.
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_script.h"
#include "versus_live_service.h"

// USXBoxLiveRef::execGetLoggedInUserName
void USXBoxLiveRef::execGetLoggedInUserName(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetLoggedInUserName();
}

// USXBoxLiveRef::execMatchQueryJoinMatch
void USXBoxLiveRef::execMatchQueryJoinMatch(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_GET_STR(C);
    P_GET_STR(D);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchQueryJoinMatch(A, B, C, D);
}

// USXBoxLiveRef::execJoinMatchWithIp
void USXBoxLiveRef::execJoinMatchWithIp(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_STR(B);
    P_GET_STR(C);
    P_FINISH;
    unk_3923c0->Matchmaking->JoinMatchWithIp(A, B, C);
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
    P_GET_INT(A);
    P_GET_STR(B);
    P_GET_STR(C);
    P_GET_INT(D);
    P_FINISH;
    unk_3923c0->Matchmaking->CreateMatch(A, B, C, D);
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
    P_GET_INT(A);
    P_GET_INT(B);
    P_GET_INT(C);
    P_GET_STR(D);
    P_FINISH;
    unk_3923c0->Matchmaking->AnswerGameInvite(A, B, C, D);
}

// USXBoxLiveRef::execJoinAcceptedGameInvite: reads its parameters and does nothing with them
void USXBoxLiveRef::execJoinAcceptedGameInvite(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_STR(B);
    P_FINISH;
}

// USXBoxLiveRef::execFriendJoinMatch: reads its parameters and does nothing with them
void USXBoxLiveRef::execFriendJoinMatch(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_GET_STR(C);
    P_FINISH;
}

// USXBoxLiveRef::execPlayerSendFeedback: reads its parameters and does nothing with them
void USXBoxLiveRef::execPlayerSendFeedback(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(A);
    P_GET_INT(B);
    P_GET_INT(C);
    P_GET_INT(D);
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
    *(FString *)Result = unk_3bca68;
}

// USXBoxLiveRef::execIPJoinGetServerName
void USXBoxLiveRef::execIPJoinGetServerName(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = unk_3bca74;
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
    P_GET_INT(A);
    P_GET_INT(B);
    P_GET_INT(C);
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
    P_GET_STR(A);
    P_GET_INT(B);
    P_GET_INT(C);
    P_GET_INT(D);
    P_GET_INT(E);
    P_GET_INT(F);
    P_GET_INT(G);
    P_GET_STR(H);
    P_GET_INT(I);
    P_GET_INT(J);
    P_GET_INT(K);
    P_GET_INT(L);
    P_GET_INT(M);
    P_FINISH;
    INT Count;
    if (M >= 7200
        || (Count = unk_3923c0->Matchmaking->MatchQuery(A, B, C, D, E, F, G, H, 0, (L & 8) > 0, K,
                                                   (L & 1) > 0, (L & 2) > 0, (L & 4) > 0, J, I,
                                                   M)) <= 0) {
        Count = unk_3923c0->Matchmaking->MatchQuery(A, B, C, D, E, F, G, H, 0, (L & 8) > 0, K,
                                               (L & 1) > 0, (L & 2) > 0, (L & 4) > 0, J, I, -1);
    }
    *(INT *)Result = Count;
}
