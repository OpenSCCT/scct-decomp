// versus_ubi_client_invited.cpp -- a friend asks the player to join a match
//
// Class, method and constant names are ours. The events are numbered: nothing names them.
#include "versus_ubi_client_events.h"
#include "versus_app_from_ansi.h"
#include "versus_ubi_array_inlines.h"

#define INVITE_NAME_LENGTH 0x10

// What the menus have to show; the object that owns it is versus_gameservice.h's unk_3923c0.
struct FUbiNotices {
    BYTE unk_0[0x58];
    DWORD unk_58 : 17;                     // 0x58
    DWORD bInvited : 1;
};
struct UnkType_3923C0 {
    BYTE unk_0[0x184];
    FUbiNotices *Notices;                  // 0x184
};
extern UnkType_3923C0 *unk_3923c0;

// FUbiClient::Invited
void FUbiClient::Invited(const ANSICHAR *Name, const FUbiInviteMessage *Message, INT C)
{
    FUbiInviteHeader Header;
    Header.RoomId = Message->RoomId;
    Header.unk_4 = Message->unk_4;
    Header.GroupId = Message->GroupId;
    Header.Length = Message->Length;
    if (Room.unk_410 && Room.RoomId == Header.RoomId && Room.GroupId == Header.GroupId)
        return;
    INT Index = -1;
    for (INT i = 0; i < Invites.Num(); i++) {
        if (_stricmp(Name, appToAnsi(Invites(i).Name, 0)) == 0) {
            Index = i;
            break;
        }
    }
    BYTE bNew = 0;
    if (Index == -1) {
        Index = Invites.FArray::Add(1, sizeof(FUbiInvite));
        UnkType_3923C0 *Object = unk_3923c0;
        bNew = 1;
        Object->Notices->bInvited = bNew;
    }
    Invites(Index).RoomId = Header.RoomId;
    Invites(Index).unk_4 = Header.unk_4;
    Invites(Index).GroupId = Header.GroupId;
    appStrncpy(Invites(Index).Name, appAnsiToText(Name, 0), INVITE_NAME_LENGTH);
    if (Header.Length > 0)
        appStrncpy(Invites(Index).Text, appAnsiToText(Message->Text, 0), Header.Length + 1);
    else
        appStrncpy(Invites(Index).Text, appAnsiToText("", 0), Header.Length + 1);
    if (bNew)
        Owner->NotifyOnLineEvent(0x1d);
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
