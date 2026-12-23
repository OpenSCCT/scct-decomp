// versus_ubi_client_logon_events.cpp -- what the ubi.com client does when the logon is answered
//
// Class, method and constant names are ours. The events and the service's reasons are numbers:
// nothing names them.
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_events.h"
#include "versus_gameservice_subsystem.h"

// FUbiClient::ConnectAnswered
void FUbiClient::ConnectAnswered(BYTE Result, INT Reason)
{
    INT Event;
    if (Result == UBI_RESULT_Ok) {
        UnkFunc_10b3c960();
        Owner->NotifyLogonEvent(0x4e);
        return;
    }
    switch (Reason) {
    case 4:
        Event = 0xa;
        break;
    case 15:
        Event = 0x41;
        break;
    case 3:
        Event = 0xb;
        break;
    case 1:
        Event = 0x53;
        break;
    case 10:
        Event = 0x5c;
        break;
    case 50:
        Event = 0x5e;
        break;
    case 501:
        Event = 0x44;
        break;
    case 100:
        Event = 0x45;
        break;
    case 502:
        Event = 0x43;
        break;
    default:
        Event = 0x39;
        break;
    case 512:
        Event = 0x42;
        break;
    }
    Owner->Accounts.Remove(Owner->CurrentAccount);
    unk_159c = 0;
    Owner->Logout(0);
    Owner->NotifyLogonEvent(Event);
}

// FUbiClient::ServerAddressAnswered
void FUbiClient::ServerAddressAnswered(BYTE Result, const ANSICHAR *Address, INT Port, INT Reason)
{
    if (Result == UBI_RESULT_Ok) {
        if (RequestMatchInfo(Address, Port))
            return;
        unk_159c = 0;
        Owner->Logout(0);
        Owner->NotifyLogonEvent(0x39);
    } else {
        Owner->Accounts.Remove(Owner->CurrentAccount);
        unk_159c = 0;
        Owner->Logout(0);
        Owner->NotifyLogonEvent(0x39);
    }
}

// FUbiClient::CreateAccountAnswered
void FUbiClient::CreateAccountAnswered(BYTE Result, INT Reason)
{
    INT Event;
    if (Result == UBI_RESULT_Ok) {
        Event = 0x65;
    } else {
        switch (Reason) {
        case 1:
            Event = 0x46;
            break;
        case 100:
            Event = 0x45;
            break;
        case 2:
            Event = 0x47;
            break;
        case 3:
            Event = 0x48;
            break;
        case 5:
            Event = 0x49;
            break;
        case 11:
            Event = 0x4a;
            break;
        case 13:
            Event = 0x4b;
            break;
        default:
            Event = 0x39;
            break;
        }
        Owner->Accounts.Remove(Owner->CurrentAccount);
    }
    unk_159c = 0;
    Owner->NotifyLogonEvent(Event);
}

// FUbiClient::LogonAnswered
void FUbiClient::LogonAnswered(BYTE Result, const ANSICHAR *Name, INT C, INT D, INT E, INT F, INT G,
                               INT H, INT Reason)
{
    if (Owner->CurrentAccount == -1)
        return;
    if (appStricmp(*Owner->Accounts(Owner->CurrentAccount).Name, appFromAnsi(Name, 0)) != 0)
        return;
    if (unk_159c != 2)
        return;
    if (Result == UBI_RESULT_Ok) {
        UnkFunc_10b3c980(appToAnsi(*Owner->NewPassword, 0), Name, C, F, E);
    } else {
        INT Event;
        if (Reason == 13)
            Event = 0xac;
        else
            Event = 0x39;
        Owner->NewName.Empty();
        Owner->NewPassword.Empty();
        Owner->NotifyLogonEvent(Event);
    }
}

// FUbiClient::MessageOfTheDay
void FUbiClient::MessageOfTheDay(BYTE Result, const ANSICHAR *Ubi, const ANSICHAR *Game, INT Reason)
{
    if (Result == UBI_RESULT_Ok) {
        memset(UbiMOTD, 0, sizeof(UbiMOTD));
        memset(GameMOTD, 0, sizeof(GameMOTD));
        appStrncpy(UbiMOTD, appFromAnsi(Ubi, 0), 0x201);
        appStrncpy(GameMOTD, appFromAnsi(Game, 0), 0x201);
        unk_4b4 = 1;
    }
}

// FUbiClient::LobbyServiceAnswered
void FUbiClient::LobbyServiceAnswered(BYTE Result, INT Reason)
{
    if (Result == UBI_RESULT_Ok) {
        bUnkService1 = 1;
        LoginState = 5;
        bUnkService2 = UnkFunc_10b3c9d0(0, 0);
        UnkFunc_10b3ca40();
        bUnkService3 = UnkFunc_10b3cc60("en");
        StartLadderService();
        RequestStandings(0, 0);
        FString Language = Stats.GetLanguage();
        UnkFunc_10b3c9a0(appToAnsi(*Language, 0));
        Owner->SendEmptyGroup();
    } else {
        bUnkService1 = 0;
        Owner->NotifyLogonEvent(0x39);
    }
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
FMalloc **Driver_MallocAddress()
{
    return &GMalloc;
}
