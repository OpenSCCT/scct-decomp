// versus_ubi_message_buffer.h -- the datagrams of the ubi.com library's CD key requests
//
// CMessageBuffer, clCDKeyMessage and clSimpleMessage are named by the type information of the
// image. UbiDatagram and UbiDatagramSocket have none: their names are invented, like those of
// all the members.

#ifndef VERSUS_UBI_MESSAGE_BUFFER_H
#define VERSUS_UBI_MESSAGE_BUFFER_H

#include "versus_ubi_cd_key_data.h"

// A datagram on its way out or just come in.
struct UbiDatagram {
    char Host[129];
    bool unk_81;
    unsigned short Port;
    char* Data;
    int Size;
};

// UbiDatagramSocket: a socket for datagrams, with the sizes its buffers are to have.
class UbiDatagramSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { ErrorConnectionReset = 10054 };

    UbiDatagramSocket( int InSendBufferSize, int InReceiveBufferSize );
    ~UbiDatagramSocket();

    bool Open( unsigned Address, unsigned short Port, bool bBroadcast, bool bReuseAddress );
    char* Receive( char* Host, unsigned short* Port, int* Size );
    bool SendTo( const char* Data, int Size, const char* Host, unsigned short Port );

    int SendBufferSize;
    int ReceiveBufferSize;
    int unk_0c[4];
    int Error;
};

// clSimpleMessage: a list of data, enciphered as a whole.
class clSimpleMessage : public clExtalloc_Override_Baseclass {
public:
    virtual ~clSimpleMessage();

    bool Write( char* Target, int* TargetSize );
    bool Read( clDataList* Values );

    unsigned char Type;
    void* Cipher;
    char* Data;
    unsigned Size;
};

// clCDKeyMessage: a message to or from the server of the CD keys.
class clCDKeyMessage : public clSimpleMessage {
public:
    clCDKeyMessage( const clDataList* Values );
    clCDKeyMessage( const char* Bytes, int BytesSize );

    virtual ~clCDKeyMessage()
    {
    }
};

// CMessageBuffer: sends and receives the messages, and keeps those that wait to be sent.
class CMessageBuffer : public clExtalloc_Override_Baseclass {
public:
    CMessageBuffer( unsigned short InPort );
    virtual ~CMessageBuffer();

    bool SendAll();
    bool Receive( char* Host, unsigned short* InPort, clDataList* Message );
    bool Post( const char* Host, unsigned short ToPort, const clDataList& Message );
    void Clear();
    void ClearIncoming();
    void ClearOutgoing();

    UbiDatagramSocket* Socket;
    bool bOpen;
    unsigned short Port;
    ExtAlloc::list<UbiDatagram*> Incoming;
    ExtAlloc::list<UbiDatagram*> Outgoing;
};

#endif
