// internet_links.h -- the script classes that own a socket
// Member names, types and offsets are those of the script packages. So are the class sizes.
#ifndef VERSUS_IPDRV_INTERNET_LINKS_H
#define VERSUS_IPDRV_INTERNET_LINKS_H

#include "../actor/info.h"

class FResolveInfo;

// Engine.InternetInfo, 0x2f8 bytes
class AInternetInfo : public AInfo {
public:
    virtual ~AInternetInfo();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// IpDrv.InternetLink.IpAddr
struct FIpAddr {
    INT Addr;
    INT Port;
};

// IpDrv.InternetLink, 0x314 bytes
class AInternetLink : public AInternetInfo {
public:
    AInternetLink();
    static void InternalConstructor(void *Mem);
    virtual ~AInternetLink();
    virtual void Destroy();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT &GetSocket() { return Socket; }

    // Events: each calls the script function of its name.
    void eventResolveFailed();

    // Functions that scripts call.
    void execGetLastError(FFrame &Stack, void *const Result);
    void execGetLocalIP(FFrame &Stack, void *const Result);
    void execIpAddrToString(FFrame &Stack, void *const Result);
    void execIsDataPending(FFrame &Stack, void *const Result);
    void execParseURL(FFrame &Stack, void *const Result);
    void execResolve(FFrame &Stack, void *const Result);
    void execStringToIpAddr(FFrame &Stack, void *const Result);

    BYTE LinkMode;
    INT Socket;
    INT Port;
    INT RemoteSocket;
    FResolveInfo *PrivateResolveInfo;
    INT DataPending;
    BYTE ReceiveMode;
    void eventResolved(FIpAddr Addr);
};


// IpDrv.InternetLink.ELinkMode
enum ELinkMode {
    MODE_Text,
    MODE_Line,
    MODE_Binary
};

// IpDrv.InternetLink.EReceiveMode
enum EReceiveMode {
    RMODE_Manual,
    RMODE_Event
};

// IpDrv.TcpLink.ELinkState
enum ELinkState {
    STATE_Initialized,
    STATE_Ready,
    STATE_Listening,
    STATE_Connecting,
    STATE_Connected,
    STATE_ListenClosePending,
    STATE_ConnectClosePending,
    STATE_ListenClosing,
    STATE_ConnectClosing,
};

// IpDrv.TcpLink, 0x330 bytes
class ATcpLink : public AInternetLink {
public:
    ATcpLink() { LinkState = STATE_Initialized; }
    static void InternalConstructor(void *Mem);
    virtual ~ATcpLink();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL ShouldTickInEntry();
    virtual void PostScriptDestroyed();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void CheckConnectionQueue();
    void PollConnections();
    void CheckConnectionAttempt();
    void ShutdownConnection();
    UBOOL FlushSendBuffer();

    // Events: each calls the script function of its name.
    void eventReceivedBinary(INT Count, BYTE *B);
    void eventReceivedLine(const FString &Line);
    void eventClosed();
    void eventAccepted();
    void eventOpened();

    // Functions that scripts call.
    void execBindPort(FFrame &Stack, void *const Result);
    void execClose(FFrame &Stack, void *const Result);
    void execIsConnected(FFrame &Stack, void *const Result);
    void execListen(FFrame &Stack, void *const Result);
    void execOpen(FFrame &Stack, void *const Result);
    void execReadBinary(FFrame &Stack, void *const Result);
    void execReadText(FFrame &Stack, void *const Result);
    void execSendBinary(FFrame &Stack, void *const Result);
    void execSendText(FFrame &Stack, void *const Result);

    BYTE LinkState;
    FIpAddr RemoteAddr;
    UClass *AcceptClass;
    TArrayNoInit<BYTE> SendFIFO;
    void eventReceivedText(const FString &Text);
};

// IpDrv.UdpLink, 0x32c bytes
class AUdpLink : public AInternetLink {
public:
    AUdpLink();
    static void InternalConstructor(void *Mem);
    virtual ~AUdpLink();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void PostScriptDestroyed();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void sendData(void *data, int dataSize, DWORD addr, DWORD port);
    INT GetPlateFormCPP();

    // Events: each calls the script function of its name.
    void eventReceivedBinary(FIpAddr Addr, INT Count, BYTE *B);
    void eventReceivedLine(FIpAddr Addr, const FString &Line);

    // Functions that scripts call.
    void execBindPort(FFrame &Stack, void *const Result);
    void execGetPlateForm(FFrame &Stack, void *const Result);
    void execReadBinary(FFrame &Stack, void *const Result);
    void execReadText(FFrame &Stack, void *const Result);
    void execSendBinary(FFrame &Stack, void *const Result);
    void execSendText(FFrame &Stack, void *const Result);

    INT BroadcastAddr;
    BITFIELD debugUseAnonymousPlateform : 1;
    FLOAT lastFrameTime;
    FLOAT cumFrameTime;
    INT nbFrameTimes;
    FLOAT currentFrameTime;
    void eventReceivedText(FIpAddr Addr, const FString &Text);
};

#endif
