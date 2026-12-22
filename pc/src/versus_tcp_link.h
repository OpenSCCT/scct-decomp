// versus_tcp_link.h -- the script class IpDrv.TcpLink
//
// Member names, offsets and the link states come from the retail script package.
#ifndef VERSUS_TCP_LINK_H
#define VERSUS_TCP_LINK_H

#include "versus_ipdrv_links.h"

enum ELinkMode {
    MODE_Text,
    MODE_Line,
    MODE_Binary
};

enum EReceiveMode {
    RMODE_Manual,
    RMODE_Event
};

enum ELinkState {
    STATE_Initialized,
    STATE_Ready,
    STATE_Listening,
    STATE_Connecting,
    STATE_Connected,
    STATE_ListenClosePending,
    STATE_ConnectClosePending,
    STATE_ListenClosing,
    STATE_ConnectClosing
};

// Hardcoded script event names, by their index in the global name table.
enum {
    NAME_ReceivedText = 0xaf49,
    NAME_ReceivedLine = 0xaf4a,
    NAME_ReceivedBinary = 0xaf4c,
    NAME_Accepted = 0xaf5d,
    NAME_Opened = 0xaf5e,
    NAME_Closed = 0xaf5f
};

void appMemcpy(void *Dest, const void *Src, INT Count);

// The bytes a link still has to send.
class FSendQueue : public TArray<BYTE> {
public:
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

class ATcpLink : public AInternetLink {
public:
    BYTE       LinkState;           // +0x314
    FIpAddr    RemoteAddr;          // +0x318
    UClass    *AcceptClass;         // +0x320
    FSendQueue SendFIFO;            // +0x324

    virtual INT Tick(FLOAT DeltaTime, ELevelTick TickType);
    void CheckConnectionQueue();
    void PollConnections();
    void CheckConnectionAttempt();
    void ShutdownConnection();
    UBOOL FlushSendBuffer();

    DECLARE_NATIVE(execBindPort)
    DECLARE_NATIVE(execIsConnected)
    DECLARE_NATIVE(execListen)
    DECLARE_NATIVE(execOpen)
    DECLARE_NATIVE(execClose)
    DECLARE_NATIVE(execReadText)
    DECLARE_NATIVE(execSendBinary)
    DECLARE_NATIVE(execSendText)
    DECLARE_NATIVE(execReadBinary)

    void eventReceivedText(const FString &Text)
    {
        struct {
            FString Text;
        } Parms;
        Parms.Text = Text;
        ProcessEvent(FindFunctionChecked((EName)NAME_ReceivedText), &Parms, 0);
    }
    void eventReceivedLine(const FString &Line)
    {
        struct {
            FString Line;
        } Parms;
        Parms.Line = Line;
        ProcessEvent(FindFunctionChecked((EName)NAME_ReceivedLine), &Parms, 0);
    }
    void eventReceivedBinary(INT Count, BYTE *B)
    {
        struct {
            INT  Count;
            BYTE B[255];
        } Parms;
        Parms.Count = Count;
        appMemcpy(&Parms.B, B, sizeof(Parms.B));
        ProcessEvent(FindFunctionChecked((EName)NAME_ReceivedBinary), &Parms, 0);
    }
    void eventAccepted() { ProcessEvent(FindFunctionChecked((EName)NAME_Accepted), 0, 0); }
    void eventOpened() { ProcessEvent(FindFunctionChecked((EName)NAME_Opened), 0, 0); }
    void eventClosed() { ProcessEvent(FindFunctionChecked((EName)NAME_Closed), 0, 0); }
};

inline void FD_ZERO(fd_set *Set) { Set->fd_count = 0; }
inline void FD_SET(SOCKET Socket, fd_set *Set)
{
    if (Set->fd_count < 64)
        Set->fd_array[Set->fd_count++] = Socket;
}

#define P_GET_ARRAY_REF(Type, Var) Type Var##T[255]; P_GET_REF_ARRAY(Type, Var)
#define P_GET_REF_ARRAY(Type, Var) \
    GPropAddr = 0; Stack.Step(Stack.Object, Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : Var##T
#define P_GET_STR_REF(Var) FString Var##T; P_GET_REF(FString, Var)

#endif // VERSUS_TCP_LINK_H
