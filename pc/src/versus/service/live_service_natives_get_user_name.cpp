// live_service_natives_get_user_name.cpp -- USXBoxLiveRef natives that forward to the online
// service
//
// Each native reads its parameters and calls one method of the matchmaking subsystem.
#include "../build.h"
#include "../../unreal_containers.h"
#include "../script/script_frame.h"
#include "live_service.h"

// USXBoxLiveRef::execGetUserName
void USXBoxLiveRef::execGetUserName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetUserName(Index);
}

// USXBoxLiveRef::execGetLobbyName
void USXBoxLiveRef::execGetLobbyName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetLobbyName(Index);
}

// USXBoxLiveRef::execMatchQueryGetMapAmateur
void USXBoxLiveRef::execMatchQueryGetMapAmateur(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetMapAmateur(A, B);
}

// USXBoxLiveRef::execMatchQueryGetGameMode
void USXBoxLiveRef::execMatchQueryGetGameMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetGameMode(A, B);
}

// USXBoxLiveRef::execMatchQueryIsLadderGame
void USXBoxLiveRef::execMatchQueryIsLadderGame(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsLadderGame(A, B);
}

// USXBoxLiveRef::execMatchQueryGetGameLevel
void USXBoxLiveRef::execMatchQueryGetGameLevel(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetGameLevel(A, B);
}

// USXBoxLiveRef::execMatchQueryGetGameState
void USXBoxLiveRef::execMatchQueryGetGameState(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetGameState(A, B);
}

// USXBoxLiveRef::execMatchQueryGetTimeRemaining
void USXBoxLiveRef::execMatchQueryGetTimeRemaining(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetTimeRemaining(A, B);
}

// USXBoxLiveRef::execMatchQueryIsSpyAvailable
void USXBoxLiveRef::execMatchQueryIsSpyAvailable(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsSpyAvailable(A, B);
}

// USXBoxLiveRef::execMatchQueryIsSentryAvailable
void USXBoxLiveRef::execMatchQueryIsSentryAvailable(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsSentryAvailable(A, B);
}

// USXBoxLiveRef::execMatchQueryGetNumSlotsUsed
void USXBoxLiveRef::execMatchQueryGetNumSlotsUsed(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetNumSlotsUsed(A, B);
}

// USXBoxLiveRef::execMatchQueryGetMaxPlayers
void USXBoxLiveRef::execMatchQueryGetMaxPlayers(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetMaxPlayers(A, B);
}

// USXBoxLiveRef::execMatchQueryGetNbrPlayers
void USXBoxLiveRef::execMatchQueryGetNbrPlayers(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetNbrPlayers(A, B);
}

// USXBoxLiveRef::execMatchQueryGetbGamesInARowPlaying
void USXBoxLiveRef::execMatchQueryGetbGamesInARowPlaying(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetbGamesInARowPlaying(A, B);
}

// USXBoxLiveRef::execMatchQueryGetNumSlotsFree
void USXBoxLiveRef::execMatchQueryGetNumSlotsFree(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetNumSlotsFree(A, B);
}

// USXBoxLiveRef::execMatchQueryGetPrivateSlotsFree
void USXBoxLiveRef::execMatchQueryGetPrivateSlotsFree(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetPrivateSlotsFree(A, B);
}

// USXBoxLiveRef::execMatchQueryGetPublicSlotsFree
void USXBoxLiveRef::execMatchQueryGetPublicSlotsFree(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetPublicSlotsFree(A, B);
}

// USXBoxLiveRef::execMatchQueryGetPrivateSlotsUsed
void USXBoxLiveRef::execMatchQueryGetPrivateSlotsUsed(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetPrivateSlotsUsed(A, B);
}

// USXBoxLiveRef::execMatchQueryGetPublicSlotsUsed
void USXBoxLiveRef::execMatchQueryGetPublicSlotsUsed(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryGetPublicSlotsUsed(A, B);
}

// USXBoxLiveRef::execMatchQueryIsPunkBusterEnabled
void USXBoxLiveRef::execMatchQueryIsPunkBusterEnabled(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsPunkBusterEnabled(A, B);
}

// USXBoxLiveRef::execMatchQueryIsLocked
void USXBoxLiveRef::execMatchQueryIsLocked(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsLocked(A, B);
}

// USXBoxLiveRef::execMatchQueryGetCompatibilityVersion
void USXBoxLiveRef::execMatchQueryGetCompatibilityVersion(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->MatchQueryGetCompatibilityVersion(Index);
}

// USXBoxLiveRef::execActivateCdKey
void USXBoxLiveRef::execActivateCdKey(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Value);
    P_FINISH;
    unk_3923c0->Matchmaking->ActivateCdKey(Value);
}

// USXBoxLiveRef::execGetResultPlayerName
void USXBoxLiveRef::execGetResultPlayerName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetResultPlayerName(Index);
}

// USXBoxLiveRef::execMatchSetServerName
void USXBoxLiveRef::execMatchSetServerName(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Value);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetServerName(Value);
}

// USXBoxLiveRef::execMatchSetServerPassword
void USXBoxLiveRef::execMatchSetServerPassword(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Value);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetServerPassword(Value);
}

// USXBoxLiveRef::execMatchSetMapName
void USXBoxLiveRef::execMatchSetMapName(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Value);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetMapName(Value);
}

// USXBoxLiveRef::execMatchSetMapPublicName
void USXBoxLiveRef::execMatchSetMapPublicName(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Value);
    P_FINISH;
    unk_3923c0->Matchmaking->MatchSetMapPublicName(Value);
}

// USXBoxLiveRef::execBlackListGetName
void USXBoxLiveRef::execBlackListGetName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->BlackListGetName(Index);
}

// USXBoxLiveRef::execBLIgnorePlayer
void USXBoxLiveRef::execBLIgnorePlayer(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Value);
    P_FINISH;
    unk_3923c0->Matchmaking->BLIgnorePlayer(Value);
}

// USXBoxLiveRef::execBLUnIgnorePlayer
void USXBoxLiveRef::execBLUnIgnorePlayer(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Value);
    P_FINISH;
    unk_3923c0->Matchmaking->BLUnIgnorePlayer(Value);
}

// USXBoxLiveRef::execAddFriend
void USXBoxLiveRef::execAddFriend(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Value);
    P_FINISH;
    unk_3923c0->Matchmaking->AddFriend(Value);
}

// USXBoxLiveRef::execGetFriendName
void USXBoxLiveRef::execGetFriendName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetFriendName(Index);
}

// USXBoxLiveRef::execGetInvitePassword
void USXBoxLiveRef::execGetInvitePassword(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetInvitePassword(Index);
}

// USXBoxLiveRef::execGetFriendGameTitle
void USXBoxLiveRef::execGetFriendGameTitle(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetFriendGameTitle(Index);
}

// USXBoxLiveRef::execGetInviteSenderName
void USXBoxLiveRef::execGetInviteSenderName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->GetInviteSenderName(Index);
}

// USXBoxLiveRef::execRecentPlayerGetName
void USXBoxLiveRef::execRecentPlayerGetName(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = unk_3923c0->Matchmaking->RecentPlayerGetName(Index);
}

// USXBoxLiveRef::execDownloadContent
void USXBoxLiveRef::execDownloadContent(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Value);
    P_FINISH;
    unk_3923c0->Matchmaking->DownloadContent(Value);
}

// USXBoxLiveRef::execLadderDyn_GetPlayerScore
void USXBoxLiveRef::execLadderDyn_GetPlayerScore(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->LadderDyn_GetPlayerScore(A, B);
}

// USXBoxLiveRef::execLadderDyn_GetPlayerLevel
void USXBoxLiveRef::execLadderDyn_GetPlayerLevel(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->LadderDyn_GetPlayerLevel(A, B);
}

// USXBoxLiveRef::execMatchQueryIsTutoratMode
void USXBoxLiveRef::execMatchQueryIsTutoratMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsTutoratMode(A, B);
}

// USXBoxLiveRef::execMatchQueryIsAlternateMode
void USXBoxLiveRef::execMatchQueryIsAlternateMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsAlternateMode(A, B);
}

// USXBoxLiveRef::execMatchQueryIsDedicatedServerMode
void USXBoxLiveRef::execMatchQueryIsDedicatedServerMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->MatchQueryIsDedicatedServerMode(A, B);
}
