// versus_gameservice_login.cpp -- UGameServiceSubsystem::Login
#include "versus_gameservice.h"

extern ANSICHAR GServiceVersion[];       // 0x10c91240

// The client as versus_ubi_client.h declares it; FGameServiceClient is the same class.
class FUbiClient {
public:
    BYTE StartAddressService();
    BYTE RequestMatchInfo(const ANSICHAR *Address, _WORD Port);
};

// UGameServiceSubsystem::Login
void UGameServiceSubsystem::Login(INT Index, INT B)
{
    CurrentAccount = Index;
    if (Client->unk_1598 == 2) {
        if (Client->unk_159c == 1) {
            Client->UnkFunc_10b3c990(GServiceVersion, appToAnsi(*Accounts(Index).Name, 0),
                                     appToAnsi(*Accounts(Index).Password, 0), "", "", "", "");
        } else {
            const TCHAR *Password = Client->unk_159c == 2 ? *unk_64 : *Accounts(Index).Password;
            if (Client->unk_159c == 0)
                ((FUbiClient *)Client)->StartAddressService();
            Client->UnkFunc_10b3c940(appToAnsi(*Accounts(Index).Name, 0), appToAnsi(Password, 0),
                                     GServiceVersion, 1);
        }
    } else {
        ((FUbiClient *)Client)->RequestMatchInfo("", 0);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Login(UGameServiceSubsystem *Service, INT Index)
{
    Service->UGameServiceSubsystem::Login(Index, 0);
}
