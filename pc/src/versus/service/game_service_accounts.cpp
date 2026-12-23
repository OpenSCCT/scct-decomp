// game_service_accounts.cpp -- starting the ubi.com client and logging an account in
#include "gameservice.h"
#include "../game/lan/lan_settings.h"

enum { LANMODE_None = 0, LANMODE_Online = 3 };

// TArray<FUbiAccount>::Remove: the accounts have strings to free.
template<> void TArray<FUbiAccount>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (*this)(i).~FUbiAccount();
    FArray::Remove(Index, Count, sizeof(FUbiAccount));
}

// UGameServiceSubsystem::OnlineStart
void UGameServiceSubsystem::OnlineStart()
{
    if (!Client) {
        Client = new FUbiClient(this);
        ConnectResult = CONNECT_NoNews;
    }
    lan_mode = LANMODE_Online;
}

// UGameServiceSubsystem::OnlineStop
void UGameServiceSubsystem::OnlineStop()
{
    if (Client) {
        if (Client->IsConnecting()) {
            bStopAfterTick = 1;
        } else if (TickPhase == TICKPHASE_InClient) {
            bStopAfterTick = 1;
        } else {
            delete Client;
            Client = 0;
            lan_mode = LANMODE_None;
            bStopAfterTick = 0;
        }
    }
}

// UGameServiceSubsystem::Logout
void UGameServiceSubsystem::Logout(INT bSilent)
{
    CurrentAccount = -1;
    PlayerCount = 0;
    ConnectResult = CONNECT_NoNews;
    Matches.ArrayNum = 0;
    TravelOptions.Empty();
    NewName.Empty();
    NewPassword.Empty();
    Client->Pinger.RemoveAllRooms();
    SessionQuery = 0;
    Client->Reset();
}

// UGameServiceSubsystem::AddAccount
INT UGameServiceSubsystem::AddAccount(const FString &Name, const FString &Password, INT bLogin)
{
    ResetArray(Accounts);
    INT Index = Accounts.Num();
    Accounts.AddZeroed();
    Accounts(Index).Name = Name;
    Accounts(Index).Password = Password;
    if (bLogin)
        Client->LogonPurpose = LOGONFOR_NewAccount;
    return 0;
}

// UGameServiceSubsystem::RemoveAccount
void UGameServiceSubsystem::RemoveAccount(INT Index)
{
    Accounts.Remove(Index);
}

// Scaffolding for the link, not part of the unit.
void Driver_Accounts(UGameServiceSubsystem *Service, FString *Text, INT Index)
{
    Service->UGameServiceSubsystem::OnlineStart();
    Service->UGameServiceSubsystem::OnlineStop();
    Service->UGameServiceSubsystem::Logout(Index);
    Service->UGameServiceSubsystem::AddAccount(Text[0], Text[1], Index);
    Service->UGameServiceSubsystem::RemoveAccount(Index);
}

// Retail also reaches lan_mode from objects built without link-time code generation, so the linker
// has to assume that a store through a pointer may change it. Its address has the same effect.
INT *GAccountsLinkLanMode = &lan_mode;

// What the client's login functions refer to, so that this link has the same externals as theirs.
extern "C" INT __stdcall UnkFunc_10b6a6a0(FUbiServer *Socket, INT Port, const ANSICHAR *Name,
                                          const ANSICHAR *Game, const ANSICHAR *Version, INT F);
extern const ANSICHAR *GGameName;
extern const ANSICHAR *GGameVersion;
void AccountsLinkReferences(TArray<FUbiServer> *Sockets)
{
    UnkFunc_10b6a6a0(0, 0, GGameName, GGameName, GGameVersion, 0);
    Sockets->~TArray();
}

INT GClientLinkSink;
