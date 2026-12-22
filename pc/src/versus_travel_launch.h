// versus_travel_launch.h -- what a travel launcher uses to open its connection
//
// Offsets come from the retail code at 0x184060. Class names come from the class registrations;
// member names are ours unless versus_travel.h or the script packages have them.
#ifndef VERSUS_TRAVEL_LAUNCH_H
#define VERSUS_TRAVEL_LAUNCH_H

class FURL;             // before versus_travel.h, which first names it as a struct
#include "versus_travel.h"
#include "versus_ipdrv_sockets.h"

class UPackageMap;

extern FOutputDevice *GError;
extern UObject       *GObjTransientPkg;
extern SOCKET         GSpareSockets[];

// Three empty texts of the constructor: retail does not pool its literals, and these lie in the
// zeroed data (0x10c92208, 0x10c9220c, 0x10c92210).
extern const TCHAR NoAuthIDText[];
extern const TCHAR NoHostText[];
extern const TCHAR NoNameText[];

// Guessed from the class they load: the package and the name of the configured driver.
#define NAME_NetDriverPackage ((EName)0x19)
#define NAME_NetDriverClass ((EName)0xd1)

UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName, FName GroupName,
                        FName ObjectName, const TCHAR *Filename, DWORD LoadFlags,
                        UPackageMap *Sandbox);
UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName, DWORD SetFlags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);

// FAKEMATCH: the comparison is a member of FString itself (0x92bf0); the shared header's FString does
// not declare it.
class FComparedString : public FString {
public:
    UBOOL operator!=(const FString &Other) const;
};

// A game address: protocol, host, port, map and options.
class FURL {
public:
    FString         Protocol;       // +0x00
    FString         Host;           // +0x0c
    INT             Port;           // +0x18
    FString         Map;            // +0x1c
    TArray<FString> Op;             // +0x28
    FString         Portal;         // +0x34
    INT             Valid;          // +0x40

    FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type);
    ~FURL();
    UBOOL HasOption(const TCHAR *Test) const;
    const TCHAR *GetOption(const TCHAR *Match, const TCHAR *Default) const;
};

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open };
enum EChannelType { CHTYPE_None, CHTYPE_Control };

class UChannel;

// IpDrv.TcpipConnection: 0x4a04 bytes.
class UTcpipConnection : public UNetConnection {
public:
    BYTE               unk_ef4[0x26fc - 0xef4];
    TArray<UChannel *> OpenChannels;        // +0x26fc
    BYTE               unk_2708[0x4a04 - 0x2708];

    UTcpipConnection(SOCKET InSocket, UNetDriver *InDriver, sockaddr_in InRemoteAddr,
                     EConnectionState InState, UBOOL InOpenedLocally, const FURL &InURL);
    void *operator new(unsigned int Size, UObject *Outer, FName Name = NAME_None,
                       DWORD SetFlags = 0);
    void operator delete(void *) {}
    UChannel *CreateChannel(EChannelType Type, UBOOL bOpenedLocally, INT ChannelIndex);
};

// IpDrv.TcpNetDriver.
class UTcpNetDriver : public UNetDriver {
public:
    BYTE   unk_40[0x524 - 0x40];
    SOCKET Socket;                  // +0x524
    INT    SpareSocket;             // +0x528: an index into GSpareSockets, or -1
};

// The ubi.com client keeps a driver of its own for address queries.
class FUbiClient {
public:
    BYTE        unk_0[0x730];
    UNetDriver *AddressDriver;      // +0x730
};

class UGameServiceSubsystem : public UObject {
public:
    BYTE        unk_28[0x8];
    FUbiClient *Client;             // +0x30
};

class UGameEngine : public UEngine {
public:
    BYTE                   unk_28[0x18];
    UGameServiceSubsystem *GameService;     // +0x40
    BYTE                   unk_44[0xf4];
    ULevel                *GLevel;          // +0x138
    FURL                   LastURL;         // +0x13c
};

extern UGameEngine *GEngine;        // 0x10c923c0; the name is ours

#endif // VERSUS_TRAVEL_LAUNCH_H
