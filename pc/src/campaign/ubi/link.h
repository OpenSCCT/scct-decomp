// link.h -- the message connection the ubi.com library keeps over its reliable protocol

#ifndef CAMPAIGN_UBI_LINK_H
#define CAMPAIGN_UBI_LINK_H

#include "sr_protocol.h"
#include "connect_elem.h"

// The names of the classes with virtual functions come from the type information of the image.
// The names of their members are invented.

// guess: a message connection over a reliable link it owns.
class clSRPGSConnect : public clConnectElem {
public:
    clSRPGSConnect( clSRProtocol* InLink, unsigned InKeepAliveTime, unsigned char InSender,
        unsigned char InReceiver, int InTimeout );
    virtual ~clSRPGSConnect();
    virtual bool Connect( const char* Name, unsigned short InPort, unsigned short LocalPort );
    virtual bool Disconnect();
    virtual clMessage* GetMessage();
    bool Tick();
    bool IsConnected();
    bool SendMessages();
    bool ReceiveMessages();
    bool InitializeSecureTransmission();

    int SendData( const unsigned char* Data, int Size )
    {
        return ( Link->*Link->Write )( Data, Size );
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

// clSRPGSServer: waits for others to connect over the protocol.
class clSRPGSServer : public clSRPGSConnect {
public:
    clSRPGSServer( unsigned KeepAliveTime, unsigned char Sender, unsigned char Receiver,
        int Timeout );
    virtual ~clSRPGSServer();
    clSRProtocol* Accept();
    bool Listen( const char* InAddress, unsigned short InPort );
};

#endif
