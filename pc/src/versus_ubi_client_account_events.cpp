// versus_ubi_client_account_events.cpp -- the answers after which the client forgets a new account
//
// Class, method and constant names are ours. The events and the service's reasons are numbers:
// nothing names them.
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_events.h"
#include "versus_gameservice_subsystem.h"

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
        if (unk_159c == 2)
            UnkFunc_10b3c970(appToAnsi(*Owner->Accounts(Owner->CurrentAccount).Name, 0));
        else
            bUnkService1 = UnkFunc_10b3ca80(UBI_GAME_NAME, 1, 0);
    } else {
        Owner->Accounts.Remove(Owner->CurrentAccount);
        if (unk_159c == 2) {
            Owner->NewName.Empty();
            Owner->NewPassword.Empty();
        }
        unk_159c = 0;
        Owner->Logout(0);
        Owner->NotifyLogonEvent(0x39);
    }
}

// FUbiClient::ChangeAccountAnswered
void FUbiClient::ChangeAccountAnswered(BYTE Result, INT Reason)
{
    INT Event;
    if (Result == UBI_RESULT_Ok) {
        Owner->Accounts(Owner->CurrentAccount).Password = Owner->NewPassword;
        Event = 0x4f;
        Owner->Logout(0);
    } else {
        switch (Reason) {
        default:
            Event = 0x39;
            break;
        case 100:
            Event = 0x45;
            break;
        case 13:
            Event = 0x4b;
            break;
        case 11:
            Event = 0x4a;
            break;
        }
    }
    Owner->NewName.Empty();
    Owner->NewPassword.Empty();
    unk_159c = 0;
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
