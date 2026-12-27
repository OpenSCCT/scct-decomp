// level_accept_connection.cpp -- what a level answers to a new connection or channel
#include "level_received_text.h"
#include "../lib/crt/kept_text.h"
#include "../core/app_stricmp.h"
#include "../core/string_compare.h"
#include "../net/channels.h"


enum EAcceptConnection { ACCEPTC_Reject, ACCEPTC_Ignore, ACCEPTC_Accept };

// The part of the level's settings that says where it goes next.
class ALevelInfoTravel : public AActor {
public:
    BYTE    unk_2e0[0x518 - 0x2e0];
    FString NextURL;                    // +0x518
};

// ULevel::NotifyAcceptingConnection: a client only takes one while a travel launcher
// exists; a server decides by comparing its next address with a fixed text.
INT ULevel::NotifyAcceptingConnection()
{
    if (NetDriver->ServerConnection)
        return GTravelLauncher != 0;
    return ((ALevelInfoTravel *)Actors(0))->NextURL == GNoTravelText ? ACCEPTC_Ignore : ACCEPTC_Accept;
}

// ULevel::NotifyAcceptingChannel: a client takes what the server opens for actors; a server
// takes the control channel and files.
UBOOL ULevel::NotifyAcceptingChannel(UChannel *Channel)
{
    if (Channel->Connection->Driver->ServerConnection) {
        if (Channel->ChType == CHTYPE_Actor)
            return 1;
        if (Channel->ChType == CHTYPE_Control && GTravelLauncher)
            return 1;
        return 0;
    }
    if (Channel->ChIndex == 0 && Channel->ChType == CHTYPE_Control)
        return 1;
    return Channel->ChType == CHTYPE_File;
}
