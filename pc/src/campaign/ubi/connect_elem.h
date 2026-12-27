// connect_elem.h -- the connection the ubi.com online library sends messages over
//
// clConnectElem, clTCPClient, clTCPProtocol, clFifo and the message classes, with their base
// classes, are named by the type information of the image. The other classes and all names of
// members are invented after what they do.

#ifndef CAMPAIGN_UBI_CONNECT_ELEM_H
#define CAMPAIGN_UBI_CONNECT_ELEM_H

#include <stdlib.h>
#include <time.h>

#include "cl_message_queue.h"
#include "datagram_socket.h"
#include "debug_print.h"
#include "message_keys.h"
#include "tcp_protocol.h"

bool __stdcall ResolveAddress( const char* Name, unsigned int* Address );

// The kind of message a header announces, and whether a number of bytes can be such a message.
unsigned char __stdcall GetMessageKind( const unsigned char* Bytes );
bool __stdcall IsMessageSizeValid( const unsigned char* Bytes, int Size );

// DecodeDatagram: makes a message of a datagram and takes its bytes.
clMessage* __stdcall DecodeDatagram( unsigned char* Bytes, int Size, int* ConnectId,
    UbiMessageKeys* Keys );

enum {
    MESSAGE_CONNECT_ID = 6,
    EVENT_UDPCONNECT = 0xed
};

// The steps of the exchange of keys, and the seconds it may take.
enum {
    SECURE_TIMEOUT = 5,
    KEYS_PUBLIC_KEY = 1,
    KEYS_SESSION_KEY = 2,
    KEYS_CLEAR = 3
};

extern bool GRandomSeeded;                  // true once the random numbers were seeded

// clConnectElem: a connection to a service or to another player. Service messages go over a
// stream, the messages of a game as datagrams.
class clConnectElem : public virtual ExtAlloc::OverrideAllocOperators {
    friend class clConnectList;

public:
    enum Links { Stream = 2, Datagrams = 8 };

    clConnectElem( int LinkFlags, unsigned InKeepAliveTime, unsigned char InSender,
        unsigned char InReceiver, int InTimeout, int SendBufferSize, int ReceiveBufferSize );
    clConnectElem( clTCPClient* InStream, UbiDatagramSocket* InSharedLink,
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
    bool GetLocalAddress( char* Address );

    // TakeMessage: the next message, and where it came from.
    clMessage* TakeMessage( unsigned char* Source );
    clMessage* ReceiveDatagram();

    bool IsSecure() const
    {
        return bSecure;
    }

protected:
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
    void SendClearKeys();
    void SendSessionKey( unsigned int Step, const char* Bytes, unsigned int Size );
    void SendKeys( unsigned int Step, const char* Bytes, unsigned int Size );

    long LastKeepAlive;
    unsigned KeepAliveTime;
    unsigned char Sender;
    unsigned char Receiver;
    int Timeout;
    clTCPClient* Tcp;
    UbiDatagramSocket* Udp;
    UbiDatagramSocket* SharedUdp;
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
