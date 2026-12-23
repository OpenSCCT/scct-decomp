// versus_ubi_link.h -- the message connection the ubi.com library keeps over its reliable protocol

#ifndef VERSUS_UBI_LINK_H
#define VERSUS_UBI_LINK_H

#include "versus_srp_endpoint.h"
#include "versus_ubi_connect_elem.h"

// The names of the classes with virtual functions come from the type information of the image.
// The names of their members are invented.

// guess: the reliable protocol as the library's connections see it. It calls back into its own
// class through the pointers to members it keeps.
class clSRProtocol : public SrpConnection {
public:
    typedef bool ( SrpConnection::*Operation )();
    typedef int ( SrpConnection::*SendOperation )( const unsigned char* Data, int Size );

    enum { Connected = 4 };

    clSRProtocol();
    virtual ~clSRProtocol();
    virtual bool Connect( unsigned int Address, unsigned short Port, unsigned short LocalPort,
        int unk_arg4 );
    bool Read( unsigned char* Data, int Size, bool bPeek );

    int State;
    Operation Disconnect;
    Operation Close;
    Operation Tick;
    SendOperation Send;
    unsigned int unk_168;
    unsigned int unk_16c;
    unsigned int Timeout;
    unsigned int unk_174;
    unsigned int KeepAliveTime;
    unsigned char unk_17c[0x248 - 0x17c];
};

class clSRPClient : public clSRProtocol {
public:
    clSRPClient()
    {
    }

    virtual ~clSRPClient();
};

// guess: a message connection over a reliable link it owns.
class clSRPGSConnect : public clConnectElem {
public:
    clSRPGSConnect( clSRProtocol* InLink, unsigned InKeepAliveTime, unsigned char InSender,
        unsigned char InReceiver, int InTimeout );
    virtual ~clSRPGSConnect();
    virtual bool Disconnect();
    virtual clMessage* GetMessage();
    bool Tick();
    bool IsConnected();
    bool SendMessages();
    bool ReceiveMessages();

    int SendData( const unsigned char* Data, int Size )
    {
        return ( Link->*Link->Send )( Data, Size );
    }

    clSRProtocol* Link;
};

class clSRPGSClient : public clSRPGSConnect {
public:
    clSRPGSClient( unsigned KeepAliveTime, unsigned char Sender, unsigned char Receiver,
        int Timeout );
    virtual ~clSRPGSClient();
    virtual bool Connect( const char* Name, unsigned short InPort, unsigned short LocalPort );
};

#endif
