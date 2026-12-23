// versus_ubi_connect_elem.h -- the connection the ubi.com online library sends messages over
//
// clConnectElem, clTCPClient, clTCPProtocol, clFifo and the message classes, with their base
// classes, are named by the type information of the image. The other classes and all names of
// members are invented after what they do.

#ifndef VERSUS_UBI_CONNECT_ELEM_H
#define VERSUS_UBI_CONNECT_ELEM_H

#include <stdlib.h>
#include <time.h>

#include "versus_cl_message.h"
#include "versus_ubi_fifo.h"
#include "versus_ubi_rsa_keys.h"

void __cdecl UbiDebugPrint( const char* Format, ... );
void __stdcall ResolveAddress( const char* Name, unsigned int* Address );

// The kind of message a header announces, and whether a number of bytes can be such a message.
// Recorded by address, at 0x25f070 and 0x25f1a0.
unsigned char __stdcall GetMessageKind( const unsigned char* Bytes );
bool __stdcall IsMessageSizeValid( const unsigned char* Bytes, int Size );

// clRcvElement: a message that was received.
class clRcvElement : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clRcvElement( unsigned char InKind, unsigned char InPriority, short InId,
        clMessage* InMessage );
    ~clRcvElement();

    unsigned char Kind;
    unsigned char Priority;                 // as in clMessage
    short Id;
    clMessage* Message;
};

// clSendElement: the bytes of a message that waits to be sent.
class clSendElement : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clSendElement( unsigned char InKind, unsigned char InPriority, short InId,
        unsigned char* InBytes, int InSize );
    ~clSendElement();

    unsigned char Kind;
    unsigned char Priority;                 // as in clMessage
    short Id;
    unsigned char* Bytes;
    int Size;
};

// clRcvMsgQueue: the messages that arrived. The compiler makes its destructor, as the bytes of
// ~clConnectElem ask for.
class clRcvMsgQueue : public clPointerList<clRcvElement*> {
public:
    clRcvMsgQueue();

    bool Insert( short Id, clMessage* Message );
    bool Append( clMessage* Message );
    clMessage* Take();

    short Total;
};

// clSendMsgQueue: the messages that wait to be sent.
class clSendMsgQueue : public clPointerList<clSendElement*> {
public:
    clSendMsgQueue();

    bool Insert( short Id, clMessage* Message );
    bool Append( clMessage* Message );
    unsigned char* Gather( int MaxSize, int* GatheredSize );
    bool RemoveSent( int SentSize );

    short Total;
};

// UbiSessionKey: the bytes of the key both ends of a connection share.
struct UbiSessionKey {
    unsigned char* Bytes;
    unsigned Size;
};

// UbiMessageKeys: the keys a connection enciphers its messages with.
class UbiMessageKeys : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Mode { SharedKey, OwnKey };

    UbiMessageKeys( int InMode );
    ~UbiMessageKeys();

    bool EncryptWithPublicKey( UbiRsaPublicKey* Key, const unsigned char* Data, unsigned Size,
        unsigned char* Output, unsigned* OutputSize );
    bool DecryptWithPrivateKey( const unsigned char* Data, unsigned Size, unsigned char* Output,
        unsigned* OutputSize );
    void SetSessionKey( const UbiSessionKey* InKey );
    void GetPublicKey( UbiRsaPublicKey* Key );

    int unk_04;
    UbiSessionKey SessionKey;
};

// UbiSocketData: a socket with its last error, as versus_ubi_socket.h has it.
class UbiSocketData : public virtual ExtAlloc::OverrideAllocOperators {
public:
    unsigned Handle;
    int Error;
    char Kind;
};

// clTCPProtocol: what arrived on a stream and what waits to be sent on it.
class clTCPProtocol : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clTCPProtocol();
    virtual ~clTCPProtocol();

    bool SetTimeout( int InTimeout );
    bool Receive();
    bool Send();
    bool Write( const unsigned char* Bytes, int Size );
    bool Disconnect();
    bool GetAddress( unsigned* Address, unsigned short* Port );

    // GetIdleTime: the seconds since something was sent.
    unsigned GetIdleTime() const
    {
        return time( 0 ) - LastSent;
    }

    clFifo Incoming;
    clFifo Outgoing;
    UbiSocketData Socket;
    int Error;
    bool bConnected;
    long LastSent;
    long LastReceived;
    unsigned Timeout;
};

// clTCPClient: a stream this program opens itself.
class clTCPClient : public clTCPProtocol {
public:
    clTCPClient()
    {
    }

    virtual ~clTCPClient();

    bool Connect( unsigned Address, unsigned short Port );
};

// UbiDatagramLink: the socket a connection sends datagrams with.
class UbiDatagramLink : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiDatagramLink( int InSendBufferSize, int InReceiveBufferSize );
    ~UbiDatagramLink();

    bool Open( unsigned Address, unsigned short Port, bool bReuseAddress, bool bBroadcast );
    bool Close();
    bool SendTo( const unsigned char* Bytes, int Size, unsigned Address, unsigned short Port );
    unsigned char* Receive( unsigned* Address, unsigned short* Port, int* Size );

    int SendBufferSize;
    int ReceiveBufferSize;
    UbiSocketData Socket;
    int Error;
};

extern bool GRandomSeeded;                  // true once the random numbers were seeded

// clConnectElem: a connection to a service or to another player. Service messages go over a
// stream, the messages of a game as datagrams.
class clConnectElem : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Links { Stream = 2, Datagrams = 8 };

    clConnectElem( int LinkFlags, unsigned InKeepAliveTime, unsigned char InSender,
        unsigned char InReceiver, int InTimeout, int SendBufferSize, int ReceiveBufferSize );
    clConnectElem( clTCPClient* InStream, UbiDatagramLink* InSharedLink,
        unsigned InKeepAliveTime, unsigned char InSender, unsigned char InReceiver,
        int InTimeout );

    virtual ~clConnectElem();
    virtual bool Connect( const char* Name, unsigned short InPort, unsigned short LocalPort );
    virtual bool Disconnect();
    virtual clMessage* GetMessage();

    bool Update();
    bool Send( unsigned char Type, unsigned char InSender, unsigned char InReceiver,
        const clDataList* Data );
    bool SendInOrder( unsigned char Type, const clDataList* Data );
    bool SendSecure( unsigned char Type, unsigned char InSender, unsigned char InReceiver,
        const clDataList* Data );
    bool SendToGame( unsigned char Type, unsigned short Player, unsigned char Priority,
        const unsigned char* Bytes, unsigned Size );
    bool InitializeSecureTransmission();
    clMessage* TakeServiceMessage();

    // TakeMessage: the next message, and where it came from.
    clMessage* TakeMessage( unsigned char* Source );
    clMessage* ReceiveDatagram();

    bool IsSecure() const
    {
        return bSecure;
    }

private:
    // SeedRandom: seeds the random numbers once in a run.
    static void __stdcall SeedRandom()
    {
        if ( !GRandomSeeded ) {
            srand( time( 0 ) );
            GRandomSeeded = true;
        }
    }

    void SendConnectId( int Id );
    void ReadConnectId( const clDataList* Data );
    void SendConnectEvent();
    bool ReceiveMessages();
    bool SendMessages();
    bool Queue( clMessage* Message );
    bool QueueGameMessage( clGameMessage* Message );
    bool IsDatagramLinkReady();
    void HandleKeyMessage( const clDataList* Data );
    void HandlePublicKey( const clDataList* Data );
    void HandleSessionKey( const clDataList* Data );
    void ClearSecure();
    void SendSessionKey( int Step, const char* Bytes, int Size );
    void SendKeys( int Step, const char* Bytes, int Size );

    long LastKeepAlive;
    unsigned KeepAliveTime;
    unsigned char Sender;
    unsigned char Receiver;
    int Timeout;
    clTCPClient* Tcp;
    UbiDatagramLink* Udp;
    UbiDatagramLink* SharedUdp;
    clPointerList<clGameMessage*> Unsent;
    clSendMsgQueue Outgoing;
    clRcvMsgQueue Incoming;
    UbiMessageKeys* Keys;
    bool bSecure;
    int RemoteId;
    int LocalId;
    int Instance;
    unsigned Address;
    unsigned short Port;
};

#endif
