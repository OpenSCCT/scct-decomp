// versus_gameservice_accounts.cpp -- starting the ubi.com client and logging an account in
#include "versus_gameservice.h"

enum { LANMODE_None = 0, LANMODE_Online = 3 };
extern "C" INT lan_mode;                 // 0x10c88e84

// TArray<FGameServiceAccount>::Remove: the accounts have strings to free.
template<> void TArray<FGameServiceAccount>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (*this)(i).~FGameServiceAccount();
    FArray::Remove(Index, Count, sizeof(FGameServiceAccount));
}

// UGameServiceSubsystem::OnlineStart
void UGameServiceSubsystem::OnlineStart()
{
    if (!Client) {
        Client = new FGameServiceClient(this);
        unk_44 = -1;
    }
    lan_mode = LANMODE_Online;
}

// UGameServiceSubsystem::OnlineStop
void UGameServiceSubsystem::OnlineStop()
{
    if (Client) {
        if (Client->IsConnecting()) {
            unk_9c = 1;
        } else if (unk_98 == 1) {
            unk_9c = 1;
        } else {
            Client->Delete(1);
            Client = 0;
            lan_mode = LANMODE_None;
            unk_9c = 0;
        }
    }
}

// UGameServiceSubsystem::Logout
void UGameServiceSubsystem::Logout(INT bSilent)
{
    CurrentAccount = -1;
    PlayerCount = 0;
    unk_44 = -1;
    Matches.ArrayNum = 0;
    unk_58.Empty();
    unk_64.Empty();
    unk_70.Empty();
    Client->Pinger.RemoveAllRooms();
    unk_94 = 0;
    Client->Reset();
}

// UGameServiceSubsystem::AddAccount
INT UGameServiceSubsystem::AddAccount(const FString &Name, const FString &Password, INT bLogin)
{
    Accounts.Reset();
    INT Index = Accounts.Num();
    Accounts.AddZeroed();
    Accounts(Index).Name = Name;
    Accounts(Index).Password = Password;
    if (bLogin)
        Client->unk_159c = 1;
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
struct ubi_cdkey_socket;
extern "C" INT __stdcall UnkFunc_10b6a6a0(ubi_cdkey_socket *Socket, INT Port, const ANSICHAR *Name,
                                          const ANSICHAR *Game, const ANSICHAR *Version, INT F);
extern const ANSICHAR *GGameName;
extern const ANSICHAR *GGameVersion;
void AccountsLinkReferences(TArray<ubi_cdkey_socket> *Sockets)
{
    UnkFunc_10b6a6a0(0, 0, GGameName, GGameName, GGameVersion, 0);
    Sockets->~TArray();
}

INT GClientLinkSink;
