// reliable_link.cpp -- the ubi.com library's messages over its reliable protocol

#include "link.h"

enum {
    SecureTimeout = 10                      // seconds
};

// clSRPGSClient::~clSRPGSClient
clSRPGSClient::~clSRPGSClient()
{
}

// clSRProtocol::Connect: a protocol that is no client cannot connect.
bool clSRProtocol::Connect( unsigned int Address, unsigned short InPeerPort,
    unsigned short InLocalPort, bool bShared )
{
    return false;
}

// clSRProtocol::Listen: a protocol that is no server cannot listen.
bool clSRProtocol::Listen( unsigned short InPort )
{
    return false;
}

// clSRProtocol::Listen
bool clSRProtocol::Listen( const char* Address, unsigned short InPort )
{
    return false;
}

// clSRPGSConnect::clSRPGSConnect
clSRPGSConnect::clSRPGSConnect( clSRProtocol* InLink, unsigned InKeepAliveTime,
    unsigned char InSender, unsigned char InReceiver, int InTimeout )
    : clConnectElem( 0, 0, InKeepAliveTime, InSender, InReceiver, InTimeout )
{
    Link = InLink;
    Link->KeepAliveTime = InKeepAliveTime;
    Link->SilenceTime = InTimeout;
}

// clSRPGSConnect::~clSRPGSConnect
clSRPGSConnect::~clSRPGSConnect()
{
    ( Link->*Link->Abort )();
    delete Link;
}

// clSRPGSConnect::Tick: reads what arrived, sends what waits and runs the protocol.
bool clSRPGSConnect::Tick()
{
    if ( !ReceiveMessages() ) {
        Disconnect();
        return false;
    }
    SendMessages();
    return ( Link->*Link->Update )();
}

// clSRPGSConnect::Disconnect
bool clSRPGSConnect::Disconnect()
{
    ( Link->*Link->Shutdown )();
    return true;
}

// clSRPGSConnect::IsConnected
bool clSRPGSConnect::IsConnected()
{
    if ( Link->CurrentState == clSRProtocol::Connected ) {
        return true;
    }
    return false;
}

// clSRPGSConnect::Connect: a link that is no client cannot connect.
bool clSRPGSConnect::Connect( const char* Name, unsigned short InPort, unsigned short LocalPort )
{
    return false;
}

// clSRPGSConnect::GetMessage: takes the oldest message, handling the key exchange itself.
clMessage* clSRPGSConnect::GetMessage()
{
    clMessage* Message = Incoming.Take();

    if ( Message != 0 && Message->MessageKind == clMessage::Service
        && Message->Type == MESSAGE_KEYS ) {
        HandleKeyMessage( ( (clGSMessage*)Message )->Data );
        delete Message;
        return 0;
    }
    return Message;
}

// clSRPGSConnect::SendMessages: hands waiting messages to the protocol while it takes them.
bool clSRPGSConnect::SendMessages()
{
    while ( Outgoing.size() != 0 ) {
        clSendElement* Message = Outgoing.front();

        if ( SendData( Message->Bytes, Message->Size ) == 0 ) {
            break;
        }
        Outgoing.RemoveFirst();
        Outgoing.Total = Outgoing.size();
    }
    return true;
}

// clSRPGSConnect::InitializeSecureTransmission: sends the public key and waits for the other
// side's answer.
bool clSRPGSConnect::InitializeSecureTransmission()
{
    if ( bSecure ) {
        return true;
    }
    if ( Link->CurrentState != clSRProtocol::Connected ) {
        return false;
    }

    UbiRsaPublicKey PublicKey;

    Keys->GetPublicKey( &PublicKey );
    SendKeys( KEYS_PUBLIC_KEY, (const char*)&PublicKey, sizeof( PublicKey ) );

    unsigned Start = time( 0 );

    while ( time( 0 ) - Start < SecureTimeout ) {
        if ( !Tick() ) {
            return false;
        }
        delete GetMessage();
        if ( bSecure ) {
            return true;
        }
    }
    bSecure = false;
    return true;
}

// clSRPGSClient::clSRPGSClient
clSRPGSClient::clSRPGSClient( unsigned KeepAliveTime, unsigned char Sender,
    unsigned char Receiver, int Timeout )
    : clSRPGSConnect( new clSRPClient, KeepAliveTime, Sender, Receiver, Timeout )
{
}

// clSRPGSClient::Connect: resolves the address and waits until the link is up.
bool clSRPGSClient::Connect( const char* Name, unsigned short InPort, unsigned short LocalPort )
{
    ResolveAddress( Name, &Address );
    if ( !Link->Connect( Address, InPort, LocalPort, 0 ) ) {
        return false;
    }
    do {
        if ( !Tick() ) {
            return false;
        }
    } while ( !IsConnected() );
    return true;
}

// clSRPClient::~clSRPClient
clSRPClient::~clSRPClient()
{
}

// clSRPGSServer::clSRPGSServer
clSRPGSServer::clSRPGSServer( unsigned KeepAliveTime, unsigned char Sender,
    unsigned char Receiver, int Timeout )
    : clSRPGSConnect( new clSRPServer, KeepAliveTime, Sender, Receiver, Timeout )
{
}

// clSRPGSServer::~clSRPGSServer
clSRPGSServer::~clSRPGSServer()
{
}

// clSRPGSServer::Accept: the next connection that is ready, or none.
clSRProtocol* clSRPGSServer::Accept()
{
    return Link->Accept();
}

// clSRPGSServer::Listen
bool clSRPGSServer::Listen( const char* InAddress, unsigned short InPort )
{
    return Link->Listen( InAddress, InPort );
}

// clSRPServer::~clSRPServer
clSRPServer::~clSRPServer()
{
}
