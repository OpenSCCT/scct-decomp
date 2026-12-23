// versus_ubi_address_connection.cpp -- the connection of the ubi.com library's address service

#include "versus_ubi_address_service.h"

// UbiAddressConnection::UbiAddressConnection
UbiAddressConnection::UbiAddressConnection( const UbiServer* Server,
    unsigned short InLocalPort, const clDataText& InUser, const clDataText& InGame,
    const clDataText& InVersion, int Timeout )
    : LocalPort( InLocalPort )
    , User( InUser )
    , Game( InGame )
    , Version( InVersion )
{
    strncpy( ServerName, Server->Name, sizeof( ServerName ) - 1 );
    ServerPort = Server->Port;
    Link = new clSRPGSClient( Timeout, 8, 2, Timeout );
    ResolveAddress( ServerName, &ServerAddress );
    ServerAddress = ntohl( ServerAddress );
}

// UbiAddressConnection::~UbiAddressConnection
UbiAddressConnection::~UbiAddressConnection()
{
    delete Link;
}

// UbiAddressConnection::Connect
bool UbiAddressConnection::Connect()
{
    return Link->Connect( ServerName, ServerPort, LocalPort );
}

// UbiAddressConnection::Tick: handles one message, or tells the sockets the link is lost.
void UbiAddressConnection::Tick()
{
    if ( Link->Tick() ) {
        clGSMessage* Message = (clGSMessage*)Link->GetMessage();

        if ( Message != 0 ) {
            if ( Message->Type == MESSAGE_ADDRESS_SERVICE ) {
                HandleMessage( Message->Data );
            }
            delete Message;
        }
    } else {
        Sockets->FailAll();
    }
}

// UbiAddressConnection::HandleToken: the server names a token for a socket to send.
void UbiAddressConnection::HandleToken( const clDataList* Values )
{
    unsigned char Handle;
    int TokenId;
    unsigned short Port;

    if ( Values->GetNumber( &Handle, 0 ) && Values->GetNumber( &TokenId, 1 )
        && Values->GetNumber( &Port, 2 ) ) {
        UbiDebugPrint( "Received PortID: %u %u %u\n", Handle, TokenId, Port );
        Sockets->SetToken( Handle, TokenId, Port );
    }
}

// UbiAddressConnection::HandleAddress: the server saw a token and names where it came from.
void UbiAddressConnection::HandleAddress( const clDataList* Values )
{
    unsigned char Handle;
    int Address;
    unsigned short Port;

    if ( Values->GetNumber( &Handle, 0 ) && Values->GetNumber( &Address, 1 )
        && Values->GetNumber( &Port, 2 ) ) {
        Sockets->SetAddress( Handle, Address, Port );
    }
}
