// address_service_sockets.cpp -- the ubi.com library's address service and its table of sockets

#include "address_service.h"
#include "address_map.h"
#include "statics.h"

// DestroyAddress: not part of a unit; it makes the compiler emit the implicit destructor.
void DestroyAddress( LobbyServerAddress* Address )
{
    delete[] Address;
}

// The service while it runs.

// StartAddressService: connects to the address server.
int __stdcall StartAddressService( const UbiServer* Server, unsigned short LocalPort,
    const char* User, const char* Game, const char* Version, int Timeout ) throw()
{
    clDataText UserText( User );
    clDataText GameText( Game );
    clDataText VersionText( Version );

    if ( GAddressService != 0 ) {
        return UBI_ALREADY_STARTED;
    }
    GAddressService = new UbiAddressService( Server, LocalPort, UserText, GameText,
        VersionText, Timeout );
    if ( GAddressService->Connect() ) {
        return UBI_SUCCESS;
    }
    delete GAddressService;
    GAddressService = 0;
    return UBI_CONNECTION_FAILED;
}

// StopAddressService
int __stdcall StopAddressService()
{
    if ( GAddressService != 0 ) {
        delete GAddressService;
        GAddressService = 0;
        return UBI_SUCCESS;
    }
    return UBI_NOT_STARTED;
}

// TickAddressService
int __stdcall TickAddressService()
{
    if ( GAddressService != 0 ) {
        GAddressService->Tick();
        return UBI_SUCCESS;
    }
    return UBI_NOT_STARTED;
}

// RequestSocketAddress: asks for the outside address of a socket of the game.
int __stdcall RequestSocketAddress( unsigned char* Handle, UbiSendFunction Send,
    const int* SendContext, UbiAnswerFunction Answer, const int* AnswerContext )
{
    if ( GAddressService == 0 ) {
        return UBI_NOT_STARTED;
    }
    GAddressService->AddSocket( Handle, Send, SendContext, Answer, AnswerContext );
    return UBI_SUCCESS;
}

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
