// versus_level_accept_connection.cpp -- what a level answers to a new connection or channel
#include "versus_level_received_text.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern const TCHAR GNoTravelText[];     // 0x10c92450, name invented

// A channel of a connection.
class UChannel : public UObject {
public:
    UNetConnection *Connection;         // +0x28
    INT             ChIndex;            // +0x2c
    BYTE            unk_30[0x54 - 0x30];
    _WORD           ChType;             // +0x54
};

enum EChannelType { CHTYPE_None, CHTYPE_Control, CHTYPE_Actor, CHTYPE_File };

enum EAcceptConnection { ACCEPTC_Reject, ACCEPTC_Ignore, ACCEPTC_Accept };

// The part of the level's settings that says where it goes next.
class ALevelInfoTravel : public AActor {
public:
    BYTE    unk_2e0[0x518 - 0x2e0];
    FString NextURL;                    // +0x518
};

inline UBOOL operator==(const FString &A, const TCHAR *B) { return _wcsicmp(*A, B) == 0; }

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
UBOOL ULevel::NotifyAcceptingChannel(void *InChannel)
{
    UChannel *Channel = (UChannel *)InChannel;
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
