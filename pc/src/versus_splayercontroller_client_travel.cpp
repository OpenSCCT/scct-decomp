// versus_splayercontroller_client_travel.cpp -- the host lets clients in and drops them
#include "versus_splayer_moves.h"

extern "C" __declspec(dllimport) int __cdecl wcsncmp(const TCHAR *A, const TCHAR *B,
                                                     unsigned int Count);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);

// The host's side of travelling, as in versus_travel.h
class FTravelListener {
public:
    INT  unk_0;
    INT  unk_4;
    bool bLetIn;

    void TakeRequest(INT Key1, INT Key2, TCHAR *OutHost, INT *OutPort);
};
extern FTravelListener *GTravelListener;    // 0x10c8bbf0

struct FGlobalFlags {
    BYTE  unk_0[0x58];
    DWORD bUnk0 : 1;
    DWORD bUnk1 : 1;
    DWORD bRefuse : 1;                      // name invented
};
struct FGlobalContext {
    BYTE          unk_0[0x184];
    FGlobalFlags *Flags;                    // name invented
};
extern FGlobalContext *GGlobalContext;

// SBase.SPlayerController.acceptClientsConnections
void ASPlayerController::execacceptClientsConnections(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (!GGlobalContext->Flags->bRefuse)
        GTravelListener->bLetIn = true;
}

// SBase.SPlayerController.unregisterClientTravel: forgets a client that was let in. When it has
// two connections, the one that has no player yet goes.
void ASPlayerController::execunregisterClientTravel(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Key1);
    P_GET_INT(Key2);
    P_FINISH;
    if (Key1 == 0 && Key2 == 0)
        return;
    TCHAR Host[17];
    INT Port;
    GTravelListener->TakeRequest(Key1, Key2, Host, &Port);
    TArray<UNetConnection *> &Connections = XLevel->NetDriver->ClientConnections;
    INT Count = Connections.Num();
    for (INT i = 0; i < Count; i++) {
        UNetConnection *Connection = Connections(i);
        if (Port == Connection->Port && wcsncmp(Host, *Connection->Host, 16) == 0) {
            for (INT j = 0; j < Count; j++) {
                if (i == j)
                    continue;
                UNetConnection *Other = Connections(j);
                if (_wcsicmp(*Connection->Host, *Other->Host) == 0
                    && Connection->Port == Other->Port) {
                    if (!Connection->Actor)
                        delete Connection;
                    else if (!Other->Actor)
                        delete Other;
                    return;
                }
            }
            return;
        }
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_ClientTravel()
{
    EscapeNative(&ASPlayerController::execacceptClientsConnections);
    EscapeNative(&ASPlayerController::execunregisterClientTravel);
}
