// versus_live_service_lobby.cpp -- USXBoxLiveRef natives that return the server's name and address
#include "versus_build.h"
#include "versus_live_service_text.h"
#include "versus_unreal_script.h"
#include "versus_live_service.h"

// USXBoxLiveRef::execGetDebugString: this build has no debug text
void USXBoxLiveRef::execGetDebugString(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_FINISH;
    *(FString *)Result = L"";
}

// USXBoxLiveRef::execGetServerLobbyName
void USXBoxLiveRef::execGetServerLobbyName(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    FString LobbyName("");
    *(FString *)Result = unk_3923c0->Matchmaking->GetServerLobbyName();
}

// USXBoxLiveRef::execGetServerPublicIP
void USXBoxLiveRef::execGetServerPublicIP(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    FString Address = unk_3923c0->Matchmaking->GetServerPublicIP();
    *(FString *)Result = Address;
}
