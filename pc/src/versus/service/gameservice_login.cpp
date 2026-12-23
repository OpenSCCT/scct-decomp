// gameservice_login.cpp -- UGameServiceSubsystem::Logon
#include "gameservice.h"
#include "../ubi/ubi_globals.h"

// UGameServiceSubsystem::Logon
void UGameServiceSubsystem::Logon(INT Index, INT PadIndex)
{
    CurrentAccount = Index;
    if (Client->LoginState == LOGIN_AtRouter) {
        if (Client->LogonPurpose == LOGONFOR_NewAccount) {
            Client->SendNewUserRequest(GServiceVersion, appToAnsi(*Accounts(Index).Name, 0),
                                     appToAnsi(*Accounts(Index).Password, 0), "", "", "", "");
        } else {
            const TCHAR *Password
                = Client->LogonPurpose == LOGONFOR_NewPassword ? *NewName : *Accounts(
                    Index).Password;
            if (Client->LogonPurpose == LOGONFOR_Playing)
                Client->StartAddressService();
            Client->SendLogin(appToAnsi(*Accounts(Index).Name, 0), appToAnsi(Password, 0),
                                     GServiceVersion, 1);
        }
    } else {
        Client->StartConnecting("", 0);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Login(UGameServiceSubsystem *Service, INT Index)
{
    Service->UGameServiceSubsystem::Logon(Index, 0);
}
