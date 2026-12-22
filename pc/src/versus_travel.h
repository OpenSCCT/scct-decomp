// versus_travel.h -- travelling to another machine: the traveller's side and the host's side
//
// The launcher contacts a host and waits for it to let the player in. The listener collects what
// players ask of the host and answers them. Member offsets come from the retail code between
// 0x184060 and 0x185390. Names without a comment to the contrary are ours.
#ifndef VERSUS_TRAVEL_H
#define VERSUS_TRAVEL_H

#include "versus_core_natives.h"
#include "versus_malloc.h"

double __cdecl appSeconds();

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src,
                                                        unsigned int Count);

inline void appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
}

enum { TRAVEL_VERSION = 167 };      // both sides send it as "pandoraversion"

// Script events, by their index in the global name table.
enum {
    NAME_PreClientTravel = 0xf5d,
    NAME_TravelError = 0x1411,
    NAME_TravelInfo = 0x1412
};

// Why travelling failed or what the host answered.
enum ETravelNotice {
    TRAVELNOTICE_Refused = 0,
    TRAVELNOTICE_Added = 2,
    TRAVELNOTICE_NoneLeft = 3,
    TRAVELNOTICE_Changed = 4,
    TRAVELNOTICE_HostInfo = 6,
    TRAVELNOTICE_TimedOut = 7,
    TRAVELNOTICE_RequestExpired = 9,
    TRAVELNOTICE_Blacklisted = 13
};

// What the two sides tell the script about.
class UTravelNotify : public UObject {
public:
    UFunction *FindFunctionChecked(FName InName, UBOOL bGlobal = 0);

    void eventTravelError(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked((EName)NAME_TravelError), &Parms, 0);
    }
    void eventTravelInfo(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked((EName)NAME_TravelInfo), &Parms, 0);
    }
};

extern UTravelNotify *GTravelNotifyObject;

enum ETravelType { TRAVEL_Absolute };

class UTravelChannel {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03(); virtual void VirtualSlot04(); virtual void VirtualSlot05();
    virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void Close();           // +0x60
};

// Engine.NetConnection, as far as travelling uses it.
class UNetConnection {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual ~UNetConnection();      // +0x0c
    virtual void VirtualSlot04(); virtual void VirtualSlot05(); virtual void VirtualSlot06();
    virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void Destroy();         // +0x24
    virtual void VirtualSlot10(); virtual void VirtualSlot11(); virtual void VirtualSlot12();
    virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18();
    virtual void VirtualSlot19(); virtual void VirtualSlot20(); virtual void VirtualSlot21();
    virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual FString LowLevelGetRemoteAddress();     // +0x60
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void FlushNet();        // +0x70
    virtual void Tick();            // +0x74

    BYTE            unk_4[0x24];
    void           *OutVtable;      // +0x28: the connection is also an output device
    BYTE            unk_2c[0x50];
    FString         Host;           // +0x7c
    INT             Port;           // +0x88
    BYTE            unk_8c[0xe64];
    UTravelChannel *Channel;        // +0xef0

    FOutputDevice &Out() { return *(FOutputDevice *)&OutVtable; }
};

class FNetworkNotify;

// Engine.NetDriver, as far as travelling uses it.
class UNetDriver {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual ~UNetDriver();          // +0x0c
    virtual void VirtualSlot04(); virtual void VirtualSlot05(); virtual void VirtualSlot06();
    virtual void VirtualSlot07(); virtual void VirtualSlot08(); virtual void VirtualSlot09();
    virtual void VirtualSlot10(); virtual void VirtualSlot11(); virtual void VirtualSlot12();
    virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18();
    virtual void VirtualSlot19(); virtual void VirtualSlot20(); virtual void VirtualSlot21();
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual UBOOL InitConnect(FNetworkNotify *InNotify, struct FURL &URL, FString &Error); // +0x64
    virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void TickDispatch(FLOAT DeltaTime);     // +0x70

    BYTE                     unk_4[0x28];
    TArray<UNetConnection *> ClientConnections;     // +0x2c
    UNetConnection          *ServerConnection;      // +0x38
    FNetworkNotify          *Notify;                // +0x3c
};

// Who hears about new connections. Slot names follow what the retail tables hold.
class FNetworkNotify {
public:
    virtual INT NotifyAcceptingConnection();
    virtual void NotifyAcceptedConnection(UNetConnection *Connection);
    virtual UBOOL NotifyAcceptingChannel(void *Channel);
    virtual class ULevel *NotifyGetLevel();
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);
};

class ULevel : public UObject, public FNetworkNotify {
public:
    BYTE        unk_2c[0xc0];
    UNetDriver *NetDriver;          // +0xec
};

class APlayerController : public UTravelNotify {
public:
    BYTE    unk_28[0x17c];
    ULevel *XLevel;                 // +0x1a4

    void eventPreClientTravel()
    {
        ProcessEvent(FindFunctionChecked((EName)NAME_PreClientTravel), 0, 0);
    }
};

class UPlayer : public UObject {
public:
    BYTE               unk_28[0x8];
    APlayerController *Actor;       // +0x30
};

class UEngine : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void SetClientTravel(UPlayer *Player, const TCHAR *NextURL, UBOOL bItems,
                                 ETravelType TravelType);   // +0x98
};

// Contacts a host for a player who wants to travel there.
class FTravelLauncher : public FNetworkNotify {
public:
    ULevel            *Level;           // +0x04
    APlayerController *Actor;           // +0x08
    UPlayer           *Player;          // +0x0c
    FString            URL;             // +0x10
    UBOOL              bItems;          // +0x1c
    ETravelType        TravelType;      // +0x20
    UEngine           *Engine;          // +0x24
    UBOOL              unk_28;          // +0x28
    bool               bOwnNetDriver;   // +0x2c
    bool               unk_2d;          // +0x2d
    DOUBLE             StartTime;       // +0x30
    bool               bAnswered;       // +0x38
    UNetConnection    *Connection;      // +0x3c
    bool               bMasterDriver;   // +0x40
    UNetDriver        *NetDriver;       // +0x44

    FTravelLauncher(UPlayer *InPlayer, FString InURL, UBOOL bInItems, ETravelType InTravelType,
                    UEngine *InEngine, UBOOL bExtra);
    ~FTravelLauncher();
    bool Tick(FLOAT DeltaTime);
    bool ReceivedText(UNetConnection *From, const TCHAR *Text);
    void Launch(INT Key1, INT Key2);
};

extern INT GTravelKey1;             // 0x10c92200: what the host let the player in with
extern INT GTravelKey2;             // 0x10c92204

// An array that gives its storage back. The array of versus_core_natives.h has no destructor.
class FOwnedArray : public FArray {
public:
    ~FOwnedArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
};

template <class T> class TOwnedArray : public FOwnedArray {
public:
    ~TOwnedArray() { FArray::Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

// What the host announces about itself.
extern INT     GKnownRoom;          // 0x10cbca48
extern INT     GKnownLobby;         // 0x10cbca4c
extern INT     GKnownGroup;         // 0x10cbca50
extern INT     _server_locked;
extern INT     _server_punkbuster;
extern FString GKnownMapName;       // 0x10cbca68
extern FString GKnownServerName;    // 0x10cbca74

// One player who asked to be let in; 0xc0 bytes.
struct FTravelRequest {
    INT    Key1;                    // +0x00
    INT    Key2;                    // +0x04
    DOUBLE ExpireTime;              // +0x08
    TCHAR  Host[16];                // +0x10
    INT    unk_30;                  // +0x30
    INT    Port;                    // +0x34
    INT    Delay;                   // +0x38
    TCHAR  AuthID[64];              // +0x3c
    INT    Status;                  // +0xbc
};

enum {
    AUTH_Pending = 0,
    AUTH_Retry = 1,
    AUTH_Accepted = 2
};

// Answers the players who ask the host to be let in.
class FTravelListener : public FNetworkNotify {
public:
    INT                         unk_4;      // +0x04
    bool                        bLetIn;     // +0x08
    TOwnedArray<FTravelRequest> Requests;   // +0x0c

    FTravelListener(bool bInLetIn);
    ~FTravelListener();
    void Tick();
    bool ReceivedText(const TCHAR *ServerURL, UNetConnection *From, const TCHAR *Text);
    void Accept(INT Index, UNetConnection *From);
    void TakeRequest(INT Key1, INT Key2, TCHAR *OutHost, INT *OutPort);
};

#endif // VERSUS_TRAVEL_H
