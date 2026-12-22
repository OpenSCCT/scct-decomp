// versus_udp_link.h -- the script class IpDrv.UdpLink and what it inherits
//
// Member names and offsets come from the retail script package, method names from the C++ block it
// keeps for the class, and the event names from the retail name table.
#ifndef VERSUS_UDP_LINK_H
#define VERSUS_UDP_LINK_H

#include "versus_ipdrv_sockets.h"

enum { SO_BROADCAST = 0x20 };

extern "C" {
int __stdcall sendto(SOCKET Socket, const char *Buffer, int Length, int Flags, const sockaddr *To,
                     int ToLen);
ULONG __stdcall ntohl(ULONG Value);
}

// Hardcoded script event names, by their index in the global name table.
enum {
    NAME_ReceivedText = 0xaf49,
    NAME_ReceivedLine = 0xaf4a,
    NAME_ReceivedBinary = 0xaf4c
};

// The script function lookup every object has.
class UScriptObject : public UObject {
public:
    UFunction *FindFunctionChecked(FName InName, UBOOL bGlobal = 0);
};

enum ELevelTick {
    LEVELTICK_All = 2
};

// Engine.LevelInfo, as far as the links use it.
class ALevelInfo {
public:
    BYTE   unk_0[0x190];
    double TimeSeconds;             // +0x190
};

// Engine.Actor, as far as the links use it.
class AActor : public UScriptObject {
public:
    virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual INT Tick(FLOAT DeltaTime, ELevelTick TickType);     // +0x50

    BYTE        unk_28[0x1a4 - 0x28];
    ALevelInfo *Level;              // +0x1a4
    BYTE        unk_1a8[0x2f8 - 0x1a8];
};

struct FIpAddr {
    INT Addr;
    INT Port;
};

class AInternetLink : public AActor {
public:
    enum ELinkMode { MODE_Text, MODE_Line, MODE_Binary };
    enum EReceiveMode { RMODE_Manual, RMODE_Event };

    BYTE   LinkMode;                // +0x2f8
    SOCKET Socket;                  // +0x2fc
    INT    Port;                    // +0x300
    SOCKET RemoteSocket;            // +0x304
    void  *PrivateResolveInfo;      // +0x308
    INT    DataPending;             // +0x30c
    BYTE   ReceiveMode;             // +0x310

    AInternetLink();
    virtual ~AInternetLink();
    virtual INT Tick(FLOAT DeltaTime, ELevelTick TickType);

    SOCKET &GetSocket() { return Socket; }
};

struct UdpLink_eventReceivedText_Parms {
    FIpAddr Addr;
    FString Text;
};

struct UdpLink_eventReceivedLine_Parms {
    FIpAddr Addr;
    FString Line;
};

struct UdpLink_eventReceivedBinary_Parms {
    FIpAddr Addr;
    INT     Count;
    BYTE    B[255];
};

class AUdpLink : public AInternetLink {
public:
    INT   BroadcastAddr;            // +0x314
    UBOOL debugUseAnonymousPlateform : 1;   // +0x318
    FLOAT lastFrameTime;            // +0x31c
    FLOAT cumFrameTime;             // +0x320
    INT   nbFrameTimes;             // +0x324
    FLOAT currentFrameTime;         // +0x328

    AUdpLink();
    virtual ~AUdpLink();
    virtual INT Tick(FLOAT DeltaTime, ELevelTick TickType);
    void sendData(void *data, int dataSize, DWORD addr, DWORD port);

    DECLARE_NATIVE(execBindPort)
    DECLARE_NATIVE(execSendText)
    DECLARE_NATIVE(execSendBinary)
    DECLARE_NATIVE(execReadText)
    DECLARE_NATIVE(execReadBinary)

    void eventReceivedText(FIpAddr Addr, const FString &Text);
    void eventReceivedLine(FIpAddr Addr, const FString &Line);
    void eventReceivedBinary(FIpAddr Addr, INT Count, BYTE *B);
};

#endif // VERSUS_UDP_LINK_H
