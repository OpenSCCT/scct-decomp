// versus_gameservice_login.cpp -- UGameServiceSubsystem::Logon
#include "versus_gameservice.h"
#include "versus_ubi_globals.h"

// UGameServiceSubsystem::Logon
void UGameServiceSubsystem::Logon(INT Index, INT B)
{
    CurrentAccount = Index;
    if (Client->LoginState == 2) {
        if (Client->unk_159c == 1) {
            Client->UnkFunc_10b3c990(GServiceVersion, appToAnsi(*Accounts(Index).Name, 0),
                                     appToAnsi(*Accounts(Index).Password, 0), "", "", "", "");
        } else {
            const TCHAR *Password = Client->unk_159c == 2 ? *NewName : *Accounts(Index).Password;
            if (Client->unk_159c == 0)
                Client->StartAddressService();
            Client->UnkFunc_10b3c940(appToAnsi(*Accounts(Index).Name, 0), appToAnsi(Password, 0),
                                     GServiceVersion, 1);
        }
    } else {
        Client->RequestMatchInfo("", 0);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Login(UGameServiceSubsystem *Service, INT Index)
{
    Service->UGameServiceSubsystem::Logon(Index, 0);
}
