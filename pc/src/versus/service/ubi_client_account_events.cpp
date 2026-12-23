// ubi_client_account_events.cpp -- the answers after which the client forgets a new account
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "gameservice_subsystem.h"

// FString::Empty: frees the text. The body follows the unit versus-fstring-empty.
inline void FString::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// FUbiClient::ServiceLogonAnswered
void FUbiClient::ServiceLogonAnswered(BYTE Result, INT Reason)
{
    if (Result == UBI_RESULT_Ok) {
        if (LogonPurpose == LOGONFOR_NewPassword)
            UnkFunc_10b3c970(appToAnsi(*Owner->Accounts(Owner->CurrentAccount).Name, 0));
        else
            bLobbyService = UnkFunc_10b3ca80(UBI_GAME_NAME, 1, 0);
    } else {
        Owner->Accounts.Remove(Owner->CurrentAccount);
        if (LogonPurpose == LOGONFOR_NewPassword) {
            Owner->NewName.Empty();
            Owner->NewPassword.Empty();
        }
        LogonPurpose = LOGONFOR_Playing;
        Owner->Logout(0);
        Owner->NotifyLogonEvent(EVTLIVE_ERR_UNEXPECTED);
    }
}

// FUbiClient::ChangeAccountAnswered
void FUbiClient::ChangeAccountAnswered(BYTE Result, INT Reason)
{
    INT Event;
    if (Result == UBI_RESULT_Ok) {
        Owner->Accounts(Owner->CurrentAccount).Password = Owner->NewPassword;
        Event = EVTGS_LOGON_PASSWORD_MODIFIED;
        Owner->Logout(0);
    } else {
        switch (Reason) {
        default:
            Event = EVTLIVE_ERR_UNEXPECTED;
            break;
        case 100:
            Event = EVTGS_LOGON_DATABASEFAILED;
            break;
        case 13:
            Event = EVTGS_LOGON_PASSWORD_FORBIDDEN;
            break;
        case 11:
            Event = EVTGS_LOGON_PASSWORD_MALFORMED;
            break;
        }
    }
    Owner->NewName.Empty();
    Owner->NewPassword.Empty();
    LogonPurpose = LOGONFOR_Playing;
    Owner->NotifyLogonEvent(Event);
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
