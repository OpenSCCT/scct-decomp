// versus_ubi_address_service.cpp -- the ubi.com library's address service and its table of sockets

#include "versus_ubi_address_service.h"

// UbiAddressService::UbiAddressService
UbiAddressService::UbiAddressService( const UbiServer* Server, unsigned short LocalPort,
    const clDataText& User, const clDataText& Game, const clDataText& Version, int Timeout )
{
    Connection = new UbiAddressConnection( Server, LocalPort, User, Game, Version, Timeout );
    Sockets = new UbiGameSockets( Connection );
    Connection->Sockets = Sockets;
}

// UbiAddressService::~UbiAddressService
UbiAddressService::~UbiAddressService()
{
    if ( Connection != 0 ) {
        delete Connection;
    }
    if ( Sockets != 0 ) {
        delete Sockets;
    }
}

// UbiAddressService::Connect
bool UbiAddressService::Connect()
{
    return Connection->Connect();
}

// UbiAddressService::Tick
void UbiAddressService::Tick()
{
    if ( Connection != 0 ) {
        Connection->Tick();
    }
    if ( Sockets != 0 ) {
        Sockets->TickAll();
    }
}

// UbiAddressService::AddSocket
bool UbiAddressService::AddSocket( unsigned char* Handle, UbiSendFunction Send,
    const int* SendContext, UbiAnswerFunction Answer, const int* AnswerContext )
{
    *Handle = Sockets->Add( Send, SendContext, Answer, AnswerContext );
    return true;
}

// UbiGameSockets::Add: gives the socket the next handle.
unsigned char UbiGameSockets::Add( UbiSendFunction Send, const int* SendContext,
    UbiAnswerFunction Answer, const int* AnswerContext )
{
    LastHandle++;
    ( *Sockets )[LastHandle] = new clGameSocket( LastHandle, Send, SendContext, Answer,
        AnswerContext, Connection );
    return LastHandle;
}
