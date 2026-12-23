// ubi_client_friend_events.cpp -- what the ubi.com client does when the friend service calls
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "../core/app_from_ansi.h"
#include "../ubi/array_inlines.h"
#include "gameservice_subsystem.h"

#define FRIEND_NAME_LENGTH 0x10

enum { FRIEND_InGame = 8 };                // FUbiFriend::Status: in some game, or a later state

// FUbiClient::FriendServiceAnswered
void FUbiClient::FriendServiceAnswered(BYTE Result, INT Reason)
{
    if (Result == UBI_RESULT_Ok)
        bFriendService = 1;
    else
        bFriendService = 0;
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
        Friends(Index).LobbyId = -1;
        bListChanged[UBILIST_Friends] = 1;
        Friends(Index).Status = Status;
    } else if (Friends(Friend).Status != Status) {
        Friends(Friend).Status = Status;
        Stats.Friend = Friend;
        Owner->NotifyOnLineEvent(EVTLIVE_FRIEND_UPDATED);
    }
}

// FUbiClient::AddFriendAnswered
void FUbiClient::AddFriendAnswered(BYTE Result, INT Reason, const ANSICHAR *Name)
{
    bListChanged[UBILIST_Friends] = 1;
    if (Result == UBI_RESULT_Ok) {
        Owner->NotifyFriendEvent(EVTGS_FRIEND_ADDED);
    } else {
        INT Event;
        switch (Reason) {
        case 13:
            Event = EVTGS_ERR_DATABASEFAILED;
            break;
        case 14:
            Event = EVTGS_FRIEND_NOTEXIST;
            break;
        default:
            Event = EVTLIVE_ERR_UNEXPECTED;
            break;
        }
        Owner->NotifyFriendEvent((BYTE)Event);
    }
}

// FUbiClient::RemoveFriendAnswered
void FUbiClient::RemoveFriendAnswered(BYTE Result, INT Reason, const ANSICHAR *Name)
{
    bListChanged[UBILIST_Friends] = 1;
    if (Result == UBI_RESULT_Ok) {
        for (INT i = 0; i < Friends.Num(); i++) {
            if (_stricmp(Name, appToAnsi(Friends(i).Name, 0)) == 0) {
                Friends.Remove(i);
                break;
            }
        }
        Owner->NotifyFriendEvent(EVTGS_FRIEND_REMOVED);
    } else {
        INT Event;
        if (Reason != 13)
            Event = EVTLIVE_ERR_UNEXPECTED;
        else
            Event = EVTGS_ERR_DATABASEFAILED;
        Owner->NotifyFriendEvent((BYTE)Event);
    }
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
