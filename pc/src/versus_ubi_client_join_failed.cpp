// versus_ubi_client_join_failed.cpp -- why the service did not let the player into a room
//
// The method's name is ours. The events are numbered: nothing names them.
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_events.h"
#include "versus_gameservice_subsystem.h"

// FUbiClient::JoinFailed: tells the player why.
void FUbiClient::JoinFailed(_WORD Reason)
{
    switch (Reason) {
    case 1:
        Owner->NotifyOnLineEvent(0x6e);
        break;
    case 2:
        Owner->NotifyOnLineEvent(0x6f);
        break;
    case 4:
        Owner->NotifyOnLineEvent(0x70);
        break;
    case 5:
        Owner->NotifyOnLineEvent(0x71);
        break;
    case 6:
        Owner->NotifyOnLineEvent(0x72);
        break;
    case 7:
        Owner->NotifyOnLineEvent(0x73);
        break;
    case 8:
        Owner->NotifyOnLineEvent(0x74);
        break;
    case 9:
        Owner->NotifyOnLineEvent(0x75);
        break;
    case 10:
        Owner->NotifyOnLineEvent(0x76);
        break;
    case 11:
        Owner->NotifyOnLineEvent(0x77);
        break;
    case 12:
        Owner->NotifyOnLineEvent(0x78);
        break;
    case 13:
        Owner->NotifyOnLineEvent(0x79);
        break;
    case 14:
        Owner->NotifyOnLineEvent(0x7a);
        break;
    case 15:
        Owner->NotifyOnLineEvent(0x7b);
        break;
    case 16:
        Owner->NotifyOnLineEvent(0x7c);
        break;
    case 17:
        Owner->NotifyOnLineEvent(0x7d);
        break;
    case 18:
        Owner->NotifyOnLineEvent(0x7e);
        break;
    case 19:
        Owner->NotifyOnLineEvent(0x7f);
        break;
    case 20:
        Owner->NotifyOnLineEvent(0x80);
        break;
    case 21:
        Owner->NotifyOnLineEvent(0x81);
        break;
    case 22:
        Owner->NotifyOnLineEvent(0x82);
        break;
    case 23:
        Owner->NotifyOnLineEvent(0x83);
        break;
    case 24:
        Owner->NotifyOnLineEvent(0x84);
        break;
    case 25:
        Owner->NotifyOnLineEvent(0x85);
        break;
    case 26:
        Owner->NotifyOnLineEvent(0x86);
        break;
    case 27:
        Owner->NotifyOnLineEvent(0x87);
        break;
    case 30:
        Owner->NotifyOnLineEvent(0x88);
        break;
    case 31:
        Owner->NotifyOnLineEvent(0x89);
        break;
    case 32:
        Owner->NotifyOnLineEvent(0x8a);
        break;
    case 33:
        Owner->NotifyOnLineEvent(0x8b);
        break;
    case 34:
        Owner->NotifyOnLineEvent(0x8c);
        break;
    case 35:
        Owner->NotifyOnLineEvent(0x8d);
        break;
    case 36:
        Owner->NotifyOnLineEvent(0x8e);
        break;
    case 37:
        Owner->NotifyOnLineEvent(0x8f);
        break;
    case 38:
        GTravelNotifyObject->eventErrorEventLAN(0x11);
        break;
    case 39:
        Owner->NotifyOnLineEvent(0x90);
        break;
    case 40:
        Owner->NotifyOnLineEvent(0x91);
        break;
    case 41:
        Owner->NotifyOnLineEvent(0x92);
        break;
    case 42:
        Owner->NotifyOnLineEvent(0x93);
        break;
    case 43:
        Owner->NotifyOnLineEvent(0x94);
        break;
    case 44:
        Owner->NotifyOnLineEvent(0x95);
        break;
    default:
        Owner->NotifyOnLineEvent(0x6d);
        break;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_JoinFailed(FUbiClient *Client, const _WORD *Reasons)
{
    Client[0].JoinFailed(Reasons[0]);
    Client[1].JoinFailed(Reasons[1]);
}
void Driver_TravelNotify(UTravelNotify **Notify, const BYTE *Events)
{
    Notify[0]->eventErrorEventLAN(Events[0]);
    Notify[1]->eventErrorEventLAN(Events[1]);
}
