// ubi_client_accounts.cpp -- what the ubi.com client does when the logon is answered
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "gameservice_subsystem.h"

// FUbiClient::ConnectAnswered
void FUbiClient::ConnectAnswered(BYTE Result, INT Reason)
{
    INT Event;
    if (Result == UBI_RESULT_Ok) {
        UnkFunc_10b3c960();
        Owner->NotifyLogonEvent(EVTGS_LOGON_CONNECTING_WAITMODULE);
        return;
    }
    switch (Reason) {
    case 4:
        Event = EVTLIVE_LOGON_INVALIDUSER;
        break;
    case 15:
        Event = EVTGS_LOGON_INVALIDPASSWORD;
        break;
    case 3:
        Event = EVTLIVE_LOGON_DUPLICATELOGON;
        break;
    case 1:
        Event = EVTGS_LOGON_NOTREGISTERED;
        break;
    case 10:
        Event = EVTGS_LOGON_PLAYERALREADYREGISTERED;
        break;
    case 50:
        Event = EVTGS_LOGON_CLIENTINCOMPATIBLE;
        break;
    case 501:
        Event = EVTGS_LOGON_ACOUNTBANNED;
        break;
    case 100:
        Event = EVTGS_LOGON_DATABASEFAILED;
        break;
    case 502:
        Event = EVTGS_LOGON_ACOUNTBLOCKED;
        break;
    default:
        Event = EVTLIVE_ERR_UNEXPECTED;
        break;
    case 512:
        Event = EVTGS_LOGON_ACOUNTLOCKED;
        break;
    }
    Owner->Accounts.Remove(Owner->CurrentAccount);
    LogonPurpose = LOGONFOR_Playing;
    Owner->Logout(0);
    Owner->NotifyLogonEvent(Event);
}

// FUbiClient::ServerAddressAnswered
void FUbiClient::ServerAddressAnswered(BYTE Result, const ANSICHAR *Address, INT Port, INT Reason)
{
    if (Result == UBI_RESULT_Ok) {
        if (RequestMatchInfo(Address, Port))
            return;
        LogonPurpose = LOGONFOR_Playing;
        Owner->Logout(0);
        Owner->NotifyLogonEvent(EVTLIVE_ERR_UNEXPECTED);
    } else {
        Owner->Accounts.Remove(Owner->CurrentAccount);
        LogonPurpose = LOGONFOR_Playing;
        Owner->Logout(0);
        Owner->NotifyLogonEvent(EVTLIVE_ERR_UNEXPECTED);
    }
}

// FUbiClient::CreateAccountAnswered
void FUbiClient::CreateAccountAnswered(BYTE Result, INT Reason)
{
    INT Event;
    if (Result == UBI_RESULT_Ok) {
        Event = EVTGS_LOGON_ACCOUNT_CREATED;
    } else {
        switch (Reason) {
        case 1:
            Event = EVTGS_LOGON_USERNAME_EXISTS;
            break;
        case 100:
            Event = EVTGS_LOGON_DATABASEFAILED;
            break;
        case 2:
            Event = EVTGS_LOGON_USERNAME_MALFORMED;
            break;
        case 3:
            Event = EVTGS_LOGON_USERNAME_FORBIDDEN;
            break;
        case 5:
            Event = EVTGS_LOGON_USERNAME_RESERVED;
            break;
        case 11:
            Event = EVTGS_LOGON_PASSWORD_MALFORMED;
            break;
        case 13:
            Event = EVTGS_LOGON_PASSWORD_FORBIDDEN;
            break;
        default:
            Event = EVTLIVE_ERR_UNEXPECTED;
            break;
        }
        Owner->Accounts.Remove(Owner->CurrentAccount);
    }
    LogonPurpose = LOGONFOR_Playing;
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
    if (LogonPurpose != LOGONFOR_NewPassword)
        return;
    if (Result == UBI_RESULT_Ok) {
        UnkFunc_10b3c980(appToAnsi(*Owner->NewPassword, 0), Name, C, F, E);
    } else {
        INT Event;
        if (Reason == 13)
            Event = EVTGS_ERR_DATABASEFAILED;
        else
            Event = EVTLIVE_ERR_UNEXPECTED;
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
        bMessageOfTheDayReceived = 1;
    }
}

// FUbiClient::LobbyServiceAnswered
void FUbiClient::LobbyServiceAnswered(BYTE Result, INT Reason)
{
    if (Result == UBI_RESULT_Ok) {
        bLobbyService = 1;
        LoginState = LOGIN_LoggedOn;
        bFriendService = UnkFunc_10b3c9d0(0, 0);
        UnkFunc_10b3ca40();
        bLadderService = UnkFunc_10b3cc60("en");
        StartLadderService();
        RequestStandings(0, 0);
        FString Language = Stats.GetLanguage();
        UnkFunc_10b3c9a0(appToAnsi(*Language, 0));
        Owner->SendEmptyGroup();
    } else {
        bLobbyService = 0;
        Owner->NotifyLogonEvent(EVTLIVE_ERR_UNEXPECTED);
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
