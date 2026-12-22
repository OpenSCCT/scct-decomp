// versus_gameservice_create.cpp -- opening a match on the game service
#include "versus_gameservice.h"

#define STATE_HOSTING 2

extern "C" DWORD __stdcall inet_addr(const ANSICHAR *Text);
BYTE __stdcall UnkFunc_10b6eae0(ANSICHAR *Address, ANSICHAR *Netmask, INT C, INT D);

// The port the game listens on, in network byte order.
extern _WORD GListenPort;                        // 0x10c91282

// UGameServiceSubsystem::CreateMatch
void UGameServiceSubsystem::CreateMatch(INT A, FString B, FString C, INT D)
{
    Client->SetServerPassword(appToAnsi(*B, 0));
    Client->SetGamePassword(appToAnsi(*C, 0));
    if (C.Len())
        Client->MatchInfo.bPassword = 1;
    else
        Client->MatchInfo.bPassword = 0;
    // FAKEMATCH: the original is most likely an inlined setter of the client's state (0x16c66d). A
    // plain store through Client gives other registers.
    FGameServiceClient *Service = Client;
    Service->unk_157c = STATE_HOSTING;
    Client->MatchInfo.unk_cc = Client->GetFinishedPercent();
    _WORD Port = GListenPort;
    for (INT i = 0; i < 3; i++) {
        ANSICHAR Address[0x81];
        ANSICHAR Netmask[0x81];
        if (UnkFunc_10b6eae0(Address, Netmask, 0, i)) {
            Client->MatchInfo.Addresses[i].Address = inet_addr(Address);
            strcpy(Client->MatchInfo.Addresses[i].Text, Address);
            Client->MatchInfo.Addresses[i].Port = Port;
        }
    }
    if (Client->QueryAddress(-1, D))
        return;
    Client->JoinLobbyToHost(D);
}

// Scaffolding for the link, not part of the unit.
void Driver_CreateMatch(UGameServiceSubsystem *Service, FString *Texts, INT Index)
{
    Service->UGameServiceSubsystem::CreateMatch(Index, Texts[0], Texts[1], Index + 1);
}
