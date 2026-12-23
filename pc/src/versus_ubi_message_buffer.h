// versus_ubi_message_buffer.h -- the datagrams of the ubi.com library's CD key requests
//
// CMessageBuffer, clCDKeyMessage and clSimpleMessage are named by the type information of the
// image. UbiDatagram and UbiDatagramSocket have none: their names are invented, like those of
// all the members.

#ifndef VERSUS_UBI_MESSAGE_BUFFER_H
#define VERSUS_UBI_MESSAGE_BUFFER_H

#include "versus_ubi_datagram_socket.h"
#include "versus_ubi_simple_message.h"

// A datagram on its way out or just come in.
struct UbiDatagram {
    char Host[129];
    bool unk_81;
    unsigned short Port;
    char* Data;
    unsigned Size;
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
