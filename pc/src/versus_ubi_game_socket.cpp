// versus_ubi_game_socket.cpp -- a socket whose outside address the ubi.com library asks for

#include "versus_ubi_address_service.h"

// clGameSocket::clGameSocket
clGameSocket::clGameSocket( unsigned char InHandle, UbiSendFunction InSend,
    const int* InSendContext, UbiAnswerFunction InAnswer, const int* InAnswerContext,
    UbiAddressConnection* InConnection )
    : State( New )
    , Handle( InHandle )
    , TokenId( 0 )
    , LastSendTime( 0 )
    , Token( 0 )
    , Send( InSend )
    , SendContext( InSendContext )
    , Answer( InAnswer )
    , AnswerContext( InAnswerContext )
    , Connection( InConnection )
{
    ServerAddress.Address = Connection->ServerAddress;
}

// clGameSocket::~clGameSocket
clGameSocket::~clGameSocket()
{
    UbiRelease( Token );
}

// clGameSocket::Tick
void clGameSocket::Tick()
{
    switch ( State ) {
    case New:
        RequestToken();
        break;
    case SendingToken:
    case Answered:
        SendToken();
        break;
    }
}

// clGameSocket::RequestToken
void clGameSocket::RequestToken()
{
    if ( !Connection->RequestToken( Handle ) ) {
        Answer( Handle, UBI_CONNECTION_FAILED, AnswerContext, 0 );
        State = Failed;
    }
    State = WaitingForToken;
}

// clGameSocket::SetToken
void clGameSocket::SetToken( int InTokenId, unsigned short ServerPort )
{
    TokenId = InTokenId;
    ServerAddress.Port = ServerPort;
    if ( Token == 0 ) {
        Token = (unsigned long*)UbiAllocate( sizeof( unsigned long ) );
    }
    *Token = htonl( TokenId );
    State = SendingToken;
}

// clGameSocket::SetAddress
void clGameSocket::SetAddress( unsigned int Address, unsigned short Port )
{
    UbiMappedAddress Mapped;

    Mapped.Address = Address;
    Mapped.Port = Port;
    Answer( Handle, UBI_SUCCESS, AnswerContext, &Mapped );
    State = Answered;
}

// clGameSocket::SendToken: sends the token again every 25 seconds, which also keeps the way
// through the router open.
void clGameSocket::SendToken()
{
    if ( time( 0 ) - LastSendTime >= 25 ) {
        Send( Handle, SendContext, Token, sizeof( unsigned long ), &ServerAddress );
        LastSendTime = time( 0 );
    }
}

// clGameSocket::Fail
void clGameSocket::Fail()
{
    switch ( State ) {
    case WaitingForToken:
    case SendingToken:
        Answer( Handle, UBI_CONNECTION_LOST, AnswerContext, 0 );
        State = Failed;
        break;
    }
}
