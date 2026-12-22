// versus_ubi_reliable_link.cpp -- the ubi.com library's messages over its reliable protocol

#include "versus_ubi_link.h"

enum {
    KeyExchangeMessage = 0xdb
};

// UbiReliableLink::UbiReliableLink
UbiReliableLink::UbiReliableLink( SrpLink* InLink, int InKeepAliveTime, int unk_arg3,
    int unk_arg4, int InTimeout )
    : UbiMessageLink( 0, 0, InKeepAliveTime, unk_arg3, unk_arg4, InTimeout )
{
    Link = InLink;
    Link->KeepAliveTime = InKeepAliveTime;
    Link->Timeout = InTimeout;
}

// UbiReliableLink::~UbiReliableLink
UbiReliableLink::~UbiReliableLink()
{
    ( Link->*Link->Close )();
    delete Link;
}

// UbiReliableLink::Tick: reads what arrived, sends what waits and runs the protocol.
bool UbiReliableLink::Tick()
{
    if ( !ReceiveMessages() ) {
        Disconnect();
        return false;
    }
    SendMessages();
    return ( Link->*Link->Tick )();
}

// UbiReliableLink::Disconnect
bool UbiReliableLink::Disconnect()
{
    ( Link->*Link->Disconnect )();
    return true;
}

// UbiReliableLink::IsConnected
bool UbiReliableLink::IsConnected()
{
    if ( Link->State == SrpLink::Connected ) {
        return true;
    }
    return false;
}

// UbiReliableLink::ReadMessage: takes the oldest message, handling the key exchange itself.
UbiMessage* UbiReliableLink::ReadMessage()
{
    UbiMessage* Message = Incoming.Take();

    if ( Message != 0 && !Message->bInternal && Message->Type == KeyExchangeMessage ) {
        HandleKeyMessage( Message->unk_14 );
        delete Message;
        return 0;
    }
    return Message;
}

// UbiReliableLink::SendMessages: hands waiting messages to the protocol while it takes them.
bool UbiReliableLink::SendMessages()
{
    while ( Outgoing.size() != 0 ) {
        UbiPendingMessage* Message = Outgoing.front();

        if ( SendData( Message->Data, Message->Size ) == 0 ) {
            break;
        }
        Outgoing.RemoveFirst();
        Outgoing.Count = Outgoing.size();
    }
    return true;
}

// UbiSrpMessageLink::UbiSrpMessageLink
UbiSrpMessageLink::UbiSrpMessageLink( int KeepAliveTime, int unk_arg2, int unk_arg3,
    int Timeout )
    : UbiReliableLink( new UbiSrpLink, KeepAliveTime, unk_arg2, unk_arg3, Timeout )
{
}

// UbiSrpMessageLink::Connect: resolves the address and waits until the link is up.
bool UbiSrpMessageLink::Connect( const char* Name, unsigned short Port, unsigned int Timeout )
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
