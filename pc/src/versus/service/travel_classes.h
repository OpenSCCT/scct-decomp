// travel_classes.h -- travelling to another machine: the traveller and the host
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// TakeRequest.
#ifndef VERSUS_SERVICE_TRAVEL_CLASSES_H
#define VERSUS_SERVICE_TRAVEL_CLASSES_H

#include "../core/containers.h"
#include "../engine/travel_type.h"
#include "../net/network_notify.h"

class APlayerController;
class UEngine;
class UGameServiceSubsystem;
class UNetDriver;
class UPlayer;

enum { TRAVEL_VERSION = 167 };          // both sides send it as "pandoraversion"

// The names in this file are invented, except those that appear in the text of the messages.
enum ETravelRequestStatus {
    AUTH_Pending = 0,
    AUTH_Retry = 1,
    AUTH_Accepted = 2
};

#pragma pack(push, 4)

// Contacts a host for a player who wants to travel there. 0x48 bytes.
class FTravelLauncher : public FNetworkNotify {
public:
    FTravelLauncher(UPlayer *InPlayer, FString InURL, UBOOL bInItems, ETravelType InTravelType,
        UEngine *InEngine, UGameServiceSubsystem *InGameService);
    ~FTravelLauncher();
    virtual INT NotifyAcceptingConnection();
    virtual void NotifyAcceptedConnection(UNetConnection *NewConnection);
    virtual UBOOL NotifyAcceptingChannel(UChannel *Channel);
    virtual ULevel *NotifyGetLevel();
    virtual void NotifyReceivedText(UNetConnection *From, const TCHAR *Text);

    bool Tick(FLOAT DeltaTime);
    bool ReceivedText(UNetConnection *From, const TCHAR *Text);
    void Launch(INT Key1, INT Key2);

    ULevel *Level;                      // 0x04
    APlayerController *Actor;
    UPlayer *Player;
    FString URL;                        // 0x10
    UBOOL bItems;                       // 0x1c
    ETravelType TravelType;             // 0x20
    UEngine *Engine;
    UGameServiceSubsystem *GameService; // 0x28, or 0
    bool bOwnNetDriver;                 // 0x2c
    bool unk_2d;
    DOUBLE StartTime;                   // 0x30
    bool bAnswered;                     // 0x38
    UNetConnection *Connection;
    bool bMasterDriver;                 // 0x40
    UNetDriver *NetDriver;
};

// One player who asked to be let in. 0xc0 bytes.
struct FTravelRequest {
    INT Key1;
    INT Key2;
    DOUBLE ExpireTime;                  // 0x08
    TCHAR Host[16];                     // 0x10
    INT unk_30;
    INT Port;
    INT Delay;
    TCHAR AuthID[64];                   // 0x3c
    INT Status;                         // 0xbc
};

// Answers the players who ask the host to be let in. 0x18 bytes.
class FTravelListener : public FNetworkNotify {
public:
    FTravelListener(bool bInLetIn);
    ~FTravelListener();
    virtual INT NotifyAcceptingConnection();
    virtual void NotifyAcceptedConnection(UNetConnection *NewConnection);
    virtual UBOOL NotifyAcceptingChannel(UChannel *Channel);
    virtual ULevel *NotifyGetLevel();
    virtual void NotifyReceivedText(UNetConnection *From, const TCHAR *Text);

    void Tick();
    bool ReceivedText(const TCHAR *ServerURL, UNetConnection *From, const TCHAR *Text);
    void Accept(INT Index, UNetConnection *From);
    void TakeRequest(INT Key1, INT Key2, TCHAR *OutHost, INT *OutPort);

    INT unk_4;
    bool bLetIn;                        // 0x08
    TArray<FTravelRequest> Requests;    // 0x0c
};

#pragma pack(pop)

#endif // VERSUS_SERVICE_TRAVEL_CLASSES_H
