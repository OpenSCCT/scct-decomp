// ubi_client_invited.cpp -- a friend asks the player to join a match
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "../core/app_from_ansi.h"
#include "../ubi/array_inlines.h"
#include "gameservice_subsystem.h"

#define INVITE_NAME_LENGTH 0x10

// What the menus have to show; the object that owns it is service/gameservice.h's unk_3923c0.
struct FUbiNotices {
    BYTE unk_0[0x58];
    DWORD unk_58 : 17;                     // 0x58
    DWORD bInvited : 1;
};
#include "../engine/running_engine.h"

// FUbiClient::OnPeerMsg
void FUbiClient::OnPeerMsg(const ANSICHAR *Name, void *Info, unsigned int InfoSize)
{
    const FUbiInviteMessage *Message = (const FUbiInviteMessage *)Info;
    FUbiInviteHeader Header;
    Header.LobbyId = Message->LobbyId;
    Header.GroupId = Message->GroupId;
    Header.RoomId = Message->RoomId;
    Header.Length = Message->Length;
    if (Room.bValid && Room.LobbyId == Header.LobbyId && Room.RoomId == Header.RoomId)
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
    Invites(Index).LobbyId = Header.LobbyId;
    Invites(Index).GroupId = Header.GroupId;
    Invites(Index).RoomId = Header.RoomId;
    appStrncpy(Invites(Index).Name, appAnsiToText(Name, 0), INVITE_NAME_LENGTH);
    if (Header.Length > 0)
        appStrncpy(Invites(Index).Text, appAnsiToText(Message->Text, 0), Header.Length + 1);
    else
        appStrncpy(Invites(Index).Text, appAnsiToText("", 0), Header.Length + 1);
    if (bNew)
        Owner->NotifyOnLineEvent(EVTLIVE_FRIEND_NEWGAMEINVITE);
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
