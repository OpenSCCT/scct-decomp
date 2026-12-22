// versus_gameservice_tick.cpp -- UGameServiceSubsystem::Tick
#include "versus_gameservice.h"

#define LOGIN_TIMEOUT 12.0          // seconds

extern "C" __declspec(dllimport) long __cdecl time(long *Result);
extern "C" __declspec(dllimport) double __cdecl difftime(long End, long Start);

void UnkFunc_10bba2b0();

// The client as versus_ubi_client.h declares it; FGameServiceClient is the same class.
class FUbiClient {
public:
    void Tick();
    BYTE StartAddressService();
};

extern FGameServiceClient *GSocketClient;   // 0x10c9224c
extern ANSICHAR GServiceVersion[];          // 0x10c91240

// UGameServiceSubsystem::Tick
void UGameServiceSubsystem::Tick(FLOAT DeltaTime)
{
    if (GSocketClient)
        UnkFunc_10bba2b0();
    if (unk_9d && Listener) {
        unk_9d = 0;
        NotifyLogonEvent(9);
    }
    if (!Client)
        return;
    unk_98 = 0;
    if (!Client->IsConnecting()) {
        if (unk_9c) {
            OnlineStop();
            unk_98 = 2;
            return;
        }
        if (unk_44 == 1) {
            unk_44 = -1;
            Logout(0);
            NotifyLogonEvent(8);
        } else if (unk_44 == 0) {
            if (Client->unk_1598 != 2) {
                Client->UnkFunc_10b3c950(appToAnsi(*Accounts(CurrentAccount).Name, 0));
            } else {
                switch (Client->unk_159c) {
                case 2:
                    Client->UnkFunc_10b3c940(appToAnsi(*Accounts(CurrentAccount).Name, 0),
                                             appToAnsi(*unk_64, 0), GServiceVersion, 1);
                    break;
                case 1:
                    Client->UnkFunc_10b3c990(GServiceVersion,
                                             appToAnsi(*Accounts(CurrentAccount).Name, 0),
                                             appToAnsi(*Accounts(CurrentAccount).Password, 0),
                                             "", "", "", "");
                    break;
                case 0:
                    ((FUbiClient *)Client)->StartAddressService();
                    Client->UnkFunc_10b3c940(appToAnsi(*Accounts(CurrentAccount).Name, 0),
                                             appToAnsi(*Accounts(CurrentAccount).Password, 0),
                                             GServiceVersion, 1);
                    NotifyLogonEvent(0x40);
                    break;
                }
            }
            unk_44 = -1;
        }
        unk_98 = 1;
        ((FUbiClient *)Client)->Tick();
        unk_98 = 0;
        if (unk_9c) {
            OnlineStop();
            unk_98 = 2;
            return;
        }
    } else {
        if (Client->unk_1578 && difftime(time(0), Client->unk_1578) > LOGIN_TIMEOUT) {
            Client->UnkFunc_10a72f10();
            unk_44 = -1;
            Logout(0);
            NotifyLogonEvent(8);
        }
    }
    unk_98 = 2;
}

// Scaffolding for the link, not part of the unit.
void Driver_Tick(UGameServiceSubsystem *Service, FLOAT DeltaTime)
{
    Service->UGameServiceSubsystem::Tick(DeltaTime);
}
