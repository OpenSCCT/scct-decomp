// travel_listener.cpp -- the host's side of travelling: who asked to be let in
#include "../engine/travel.h"
#include "travel_game.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

extern "C" {
__declspec(dllimport) int __cdecl rand();
}

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL ParseToken(const TCHAR *&Stream, TCHAR *Result, INT MaxLen, UBOOL UseEscape);

// FTravelListener::FTravelListener
FTravelListener::FTravelListener(bool bInLetIn)
{
    bLetIn = bInLetIn;
    Requests.Empty();
}

// FTravelListener::~FTravelListener
FTravelListener::~FTravelListener()
{
}

// FTravelListener::ReceivedText: true if the text was meant for the listener.
bool FTravelListener::ReceivedText(const TCHAR *ServerURL, UNetConnection *From,
                                   const TCHAR *Text)
{
    if (ParseCommand(&Text, L"TRAVELLAUNCHER")) {
        if (ParseCommand(&Text, L"REQUEST")) {
            bool bAsked = ParseCommand(&Text, L"ASKED") != 0;
            bool bBanned = false;
            INT Delay;
            if (!bAsked && ServerURL && wcsstr(ServerURL, L"Lobby"))
                Delay = 10;
            else
                Delay = 35;
            INT Status = AUTH_Accepted;
            if (_lan_mode == LAN_MODE_CDKEYS) {
                if (!bAsked) {
                    TCHAR Name[20];
                    if (ParseToken(Text, Name, 20, 1) == 1)
                        Text++;
                    UnkType_3923C0 *Game = unk_3923c0;
                    for (INT i = 0; i < ((UGameServiceSubsystem *)Game->Matchmaking)->Client->BannedNames.Num(); i++) {
                        if (!appStricmp(Name, ((UGameServiceSubsystem *)Game->Matchmaking)->Client->BannedNames(i).Name)) {
                            bBanned = true;
                            break;
                        }
                    }
                }
                if (!Text) {
                    From->Out().Logf(L"INVALIDCDKEY");
                    From->Destroy();
                    return true;
                }
                Status = ((UGameServiceSubsystem *)unk_3923c0->Matchmaking)
                             ->CheckCDKey(FString(Text));
            }
            if ((bLetIn || bAsked) && !bBanned) {
                INT Index = Requests.FArray::Add(1, sizeof(FTravelRequest));
                appStrncpy(Requests(Index).Host, *From->Host, 16);
                Requests(Index).Port = From->Port;
                Requests(Index).Delay = Delay;
                Requests(Index).Status = Status;
                Requests(Index).AuthID[0] = 0;
                if (_lan_mode == LAN_MODE_CDKEYS && Status != AUTH_Accepted) {
                    Requests(Index).Key1 = -1;
                    Requests(Index).Key2 = -1;
                    appStrncpy(Requests(Index).AuthID, Text, 64);
                    INT Wait = 0;
                    if (Status == AUTH_Pending)
                        Wait = 3;
                    else if (Status == AUTH_Retry)
                        Wait = 5;
                    Requests(Index).ExpireTime = appSeconds() + Wait;
                } else {
                    Accept(Index, From);
                }
            } else if (bBanned) {
                From->Out().Logf(L"%s %s", L"TRAVELLAUNCHER", L"BLACKLIST");
                From->FlushNet();
            }
            return true;
        } else if (ParseCommand(&Text, L"INFOREQUEST")) {
            From->Out().Logf(L"%s %s roomid=%d lobbyid=%d parentlobbyid=%d pwd=%d version=%d pb=%d "
                             L"mapname=%s servername=%s",
                             L"TRAVELLAUNCHER", L"INFOANSWER", GKnownMatch, GKnownLobby,
                             GKnownGroup, _server_locked, TRAVEL_VERSION, _server_punkbuster,
                             *GKnownMapName, *GKnownServerName);
            From->FlushNet();
            return true;
        }
    }
    return false;
}

// FTravelListener::Accept: tells a player to come in.
void FTravelListener::Accept(INT Index, UNetConnection *From)
{
    Requests(Index).Key1 = rand();
    Requests(Index).Key2 = rand();
    Requests(Index).ExpireTime = appSeconds() + Requests(Index).Delay;
    if (!From) {
        UNetDriver *Driver = unk_3923c0->Level->NetDriver;
        if (!Driver)
            return;
        for (INT i = 0; i < Driver->ClientConnections.Num(); i++) {
            FString Address = Driver->ClientConnections(i)->LowLevelGetRemoteAddress();
            FString Wanted;
            Wanted = FString::Printf(L"%s:%d", Requests(Index).Host, Requests(Index).Port);
            if (!appStricmp(*Address, *Wanted)) {
                From = Driver->ClientConnections(i);
                break;
            }
        }
        if (!From)
            return;
    }
    From->Out().Logf(L"%s %s Key1=%d Key2=%d pandoraversion=%d", L"TRAVELLAUNCHER", L"ACCEPT",
                     Requests(Index).Key1, Requests(Index).Key2, TRAVEL_VERSION);
    From->FlushNet();
}

// Scaffolding for the link, not part of the unit.
void Driver_travel_listener(FTravelListener **Listeners, UNetConnection *From, TCHAR *Text)
{
    static FTravelListener Listener(true);
    Escape(new FTravelListener(false));
    Escape(new FTravelListener(Listeners == 0));
    Escape(&Listener);
    if (Listeners[0]->ReceivedText(Text, From, Text + 1))
        Escape(From);
    if (Listeners[1]->ReceivedText(Text + 2, From + 1, Text + 3))
        Escape(Text);
}
