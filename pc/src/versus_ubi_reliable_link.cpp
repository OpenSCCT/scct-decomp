// versus_ubi_reliable_link.cpp -- the ubi.com library's messages over its reliable protocol

#include "versus_ubi_link.h"

enum {
    KeyExchangeMessage = 0xdb
};

// clSRPGSConnect::clSRPGSConnect
clSRPGSConnect::clSRPGSConnect( clSRProtocol* InLink, int InKeepAliveTime, int unk_arg3,
    int unk_arg4, int InTimeout )
    : clConnectElem( 0, 0, InKeepAliveTime, unk_arg3, unk_arg4, InTimeout )
{
    Link = InLink;
    Link->KeepAliveTime = InKeepAliveTime;
    Link->Timeout = InTimeout;
}

// clSRPGSConnect::~clSRPGSConnect
clSRPGSConnect::~clSRPGSConnect()
{
    ( Link->*Link->Close )();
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
    return ( Link->*Link->Tick )();
}

// clSRPGSConnect::Disconnect
bool clSRPGSConnect::Disconnect()
{
    ( Link->*Link->Disconnect )();
    return true;
}

// clSRPGSConnect::IsConnected
bool clSRPGSConnect::IsConnected()
{
    if ( Link->State == clSRProtocol::Connected ) {
        return true;
    }
    return false;
}

// clSRPGSConnect::ReadMessage: takes the oldest message, handling the key exchange itself.
clMessage* clSRPGSConnect::ReadMessage()
{
    clMessage* Message = Incoming.Take();

    if ( Message != 0 && !Message->bInternal && Message->Type == KeyExchangeMessage ) {
        HandleKeyMessage( Message->unk_14 );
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

        if ( SendData( Message->Data, Message->Size ) == 0 ) {
            break;
        }
        Outgoing.RemoveFirst();
        Outgoing.Count = Outgoing.size();
    }
    return true;
}

// clSRPGSClient::clSRPGSClient
clSRPGSClient::clSRPGSClient( int KeepAliveTime, int unk_arg2, int unk_arg3,
    int Timeout )
    : clSRPGSConnect( new clSRPClient, KeepAliveTime, unk_arg2, unk_arg3, Timeout )
{
}

// clSRPGSClient::Connect: resolves the address and waits until the link is up.
bool clSRPGSClient::Connect( const char* Name, unsigned short Port, unsigned int Timeout )
{
    ResolveAddress( Name, &Address );
    if ( !Link->Connect( Address, Port, Timeout, 0 ) ) {
        return false;
    }
    do {
        if ( !Tick() ) {
            return false;
        }
    } while ( !IsConnected() );
    return true;
}
