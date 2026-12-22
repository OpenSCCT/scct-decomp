// versus_ubi_address_api.cpp -- the functions through which a game uses the ubi.com library's
// address service

#include "versus_ubi_address_service.h"

// The service while it runs.
extern UbiAddressService* GAddressService;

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
