// versus_ubi_client_friend_events.cpp -- what the ubi.com client does when the friend service calls
//
// Class, method and constant names are ours. The events are numbered: nothing names them.
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_events.h"
#include "versus_app_from_ansi.h"
#include "versus_ubi_array_inlines.h"
#include "versus_gameservice_subsystem.h"

#define FRIEND_NAME_LENGTH 0x10

enum { FRIEND_InGame = 8 };                // FUbiFriend::Status: in some game, or a later state

// FUbiClient::FriendServiceAnswered
void FUbiClient::FriendServiceAnswered(BYTE Result, INT Reason)
{
    if (Result == UBI_RESULT_Ok)
        bUnkService2 = 1;
    else
        bUnkService2 = 0;
}

// FUbiClient::FriendStatus: a friend came, left or changed what he does.
void FUbiClient::FriendStatus(const ANSICHAR *Name, INT Status, INT C, INT D, INT E,
                              const ANSICHAR *Game)
{
    INT i;
    INT Friend = -1;
    for (i = 0; i < Friends.Num(); i++) {
        if (_stricmp(Name, appToAnsi(Friends(i).Name, 0)) == 0) {
            Friend = i;
            break;
        }
    }
    if (Status >= FRIEND_InGame) {
        const TCHAR *ThisGame = appAnsiToText(UBI_GAME_NAME, 0);
        if (appStricmp(appAnsiToText(Game, 0), ThisGame) != 0)
            Status = 0;
    }
    if (Friend == -1) {
        INT Index = 0;
        for (i = 0; i < Friends.Num(); i++) {
            if (appStricmp(appAnsiToText(Name, 0), Friends(i).Name) <= 0)
                break;
            Index = i + 1;
        }
        Friends.InsertZeroed(Index);
        appStrncpy(Friends(Index).Name, appAnsiToText(Name, 0), FRIEND_NAME_LENGTH);
        Friends(Index).RoomId = -1;
        Friends(Index).GroupId = -1;
        bEvents[3] = 1;
        Friends(Index).Status = Status;
    } else if (Friends(Friend).Status != Status) {
        Friends(Friend).Status = Status;
        Stats.Friend = Friend;
        Owner->NotifyOnLineEvent(0x1c);
    }
}

// FUbiClient::AddFriendAnswered
void FUbiClient::AddFriendAnswered(BYTE Result, INT Reason, const ANSICHAR *Name)
{
    bEvents[3] = 1;
    if (Result == UBI_RESULT_Ok) {
        Owner->NotifyFriendEvent(0xa2);
    } else {
        INT Event;
        switch (Reason) {
        case 13:
            Event = 0xac;
            break;
        case 14:
            Event = 0xa4;
            break;
        default:
            Event = 0x39;
            break;
        }
        Owner->NotifyFriendEvent((BYTE)Event);
    }
}

// FUbiClient::RemoveFriendAnswered
void FUbiClient::RemoveFriendAnswered(BYTE Result, INT Reason, const ANSICHAR *Name)
{
    bEvents[3] = 1;
    if (Result == UBI_RESULT_Ok) {
        for (INT i = 0; i < Friends.Num(); i++) {
            if (_stricmp(Name, appToAnsi(Friends(i).Name, 0)) == 0) {
                Friends.Remove(i);
                break;
            }
        }
        Owner->NotifyFriendEvent(0xa3);
    } else {
        INT Event;
        if (Reason != 13)
            Event = 0x39;
        else
            Event = 0xac;
        Owner->NotifyFriendEvent((BYTE)Event);
    }
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
