// cd_key_messages.cpp -- CCDKeyProcess: the requests it sends to the CD key server
//
// The functions stand in the order of the image: the compiler gives the exception states of an
// object with ExtAlloc::OverrideAllocOperators as its base an extra one the first time a file
// destroys such an object.

#include "cd_key_process.h"
#include "crypto_calls.h"
#include "message_types.h"
#include "ubi_globals.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "simple_message.h"

// CCDKeyProcess::CCDKeyProcess
CCDKeyProcess::CCDKeyProcess( unsigned short InPort )
{
    KeepAliveTime = 0;
    Activated = 0;
    Authorized = 0;
    Validated = 0;
    StatusAsked = 0;
    Port = InPort;
    bKeepAlive = false;
    Servers.clear();
    memset( &Key, 0, sizeof( Key ) );
    memset( &Activation, 0, sizeof( Activation ) );
    Hasher = UbiCrypto::CreateHash( HashAlgorithm::Sha1 );
    Socket = new CMessageBuffer( InPort );
}

// CCDKeyProcess::~CCDKeyProcess
CCDKeyProcess::~CCDKeyProcess()
{
    delete Socket;
    Socket = 0;
    Requests.clear();
    ChallengeKinds.clear();
    for ( ExtAlloc::map<unsigned long, unsigned char*,
            _STL::less<unsigned long> >::iterator Id = AuthorizationIds.begin(); Id != AuthorizationIds.end(); ++Id ) {
        delete ( *Id ).second;
    }
    AuthorizationIds.clear();
    for ( ExtAlloc::map<unsigned char*, unsigned long,
            AuthorizationIdLess>::iterator Asked = StatusRequests.begin(); Asked != StatusRequests.end(); ++Asked ) {
        delete ( *Asked ).first;
    }
    StatusRequests.clear();
    Servers.clear();
    UbiCrypto::DestroyHash( Hasher );
}

// UbiStartClock and UbiGetElapsedTime: the milliseconds since the clock was started.
bool __cdecl UbiStartClock();
unsigned long __cdecl UbiGetElapsedTime();

// CCDKeyProcess::Tick: handles the messages that came in, for as long as the budget lasts.
bool CCDKeyProcess::Tick( unsigned long Budget )
{
    if ( bKeepAlive ) {
        SendKeepAlives();
    }
    if ( !Socket->SendAll() ) {
        return false;
    }
    UbiStartClock();

    UbiAddress From;
    unsigned short InPort;
    clDataList Message;

    while ( UbiGetElapsedTime() < Budget && Socket->Receive( From.Host, &InPort, &Message ) ) {
        HandleMessage( From.Host, InPort, Message );
    }
    CheckTimeouts();
    return true;
}

// CCDKeyProcess::RequestValidation: asks the server whether a player's key is valid.
int CCDKeyProcess::RequestValidation( const UbiAddress* To, const unsigned char* AuthorizationId,
    const char* Name, unsigned short Timeout )
{
    int Request = ++GCdKeyRequest;
    clDataList Values;
    clDataList Message;

    Message.Add( Request );
    Message.Add( KindValidation );
    Message.Add( 2 );
    Values.Add( (const char*)AuthorizationId, AuthorizationIdSize );
    Values.Add( Name );
    Message.Add( Values );
    AddAuthorizationId( Request, AuthorizationId );
    AddRequest( Request, KindValidation, Timeout, To->Host, To->Port );
    Socket->Post( To->Host, To->Port, Message );
    return Request;
}

// CCDKeyProcess::RequestDisconnection: tells the server that a player has gone.
int CCDKeyProcess::RequestDisconnection( const UbiAddress* To,
    const unsigned char* AuthorizationId )
{
    int Request = ++GCdKeyRequest;
    clDataList Values;
    clDataList Message;

    Message.Add( Request );
    Message.Add( KindDisconnection );
    Message.Add( 1 );
    Values.Add( (const char*)AuthorizationId, AuthorizationIdSize );
    Message.Add( Values );
    Socket->Post( To->Host, To->Port, Message );
    return Request;
}

// CCDKeyProcess::AnswerStatus: tells the server how far the check of a player has come.
int CCDKeyProcess::AnswerStatus( const UbiAddress* To, unsigned char* AuthorizationId,
    unsigned long Status )
{
    int Request = TakeStatusRequest( AuthorizationId );

    if ( Request == 0 ) {
        return 0;
    }

    clDataList Answer;
    clDataList Values;
    clDataList Message;

    Message.Add( Request );
    Message.Add( KindStatus );
    Message.Add( 1 );
    Values.Add( (int)Status );
    Answer.Add( MESSAGE_SUCCESS );
    Answer.Add( Values );
    Message.Add( Answer );
    Socket->Post( To->Host, To->Port, Message );
    return Request;
}

namespace _STL {
    // transform: writes what a function makes of each element of a range.
    template <class I, class O, class F>
    inline O transform( I First, I Last, O Result, F Function )
    {
        for ( ; First != Last; ++First, ++Result ) {
            *Result = Function( *First );
        }
        return Result;
    }
}

// CCDKeyProcess::RequestActivation: starts the activation of a CD key.
int CCDKeyProcess::RequestActivation( const UbiAddress* To, const CdKeyText* InKey,
    unsigned short Timeout )
{
    int Request = ++GCdKeyRequest;

    AddChallengeKind( Request, KindActivation );
    _STL::transform( InKey->Key, InKey->Key + 32, Key.Key, toupper );
    _STL::transform( InKey->Game, InKey->Game + 23, Key.Game, toupper );
    SendChallenge( Request, To, 2, Timeout );
    return Request;
}

// CCDKeyProcess::RequestAuthorization: starts the authorization of an activated key.
int CCDKeyProcess::RequestAuthorization( const UbiAddress* To, const CdKeyActivation* InActivation,
    unsigned short Timeout )
{
    int Request = ++GCdKeyRequest;

    AddChallengeKind( Request, KindAuthorization );
    memcpy( Activation.Id, InActivation->Id, sizeof( Activation.Id ) );
    _STL::transform( InActivation->Text, InActivation->Text + 23, Activation.Text, toupper );
    SendChallenge( Request, To, 3, Timeout );
    return Request;
}

#define CD_KEY_MESSAGE_KEY "SKJDHF$0maoijfn4i8$aJdnv1jaldifar93-AS_dfo;hjhC4jhflasnF3fnd"

// The cipher and whether it was made.
extern CipherModule_Blowfish GCdKeyCipher;
extern unsigned char GCdKeyCipherMade;

// FAKEMATCH: the compiler writes this function for the local static below. It destroys the cipher at exit.
extern "C" void __cdecl DestroyCdKeyCipher()
{
    GCdKeyCipher.~CipherModule_Blowfish();
}

// FAKEMATCH: the original is a function-local static CipherModule_Blowfish( Key, strlen( Key ) ). With it the compiler gives
// these same bytes without /GX, but it puts the cipher and its guard into one section, which the verifier cannot bind.
// clCDKeyMessage::GetCipher: the cipher all CD key messages share.
CryptoAlgorithm* __stdcall clCDKeyMessage::GetCipher()
{
    if ( !( GCdKeyCipherMade & 1 ) ) {
        GCdKeyCipherMade |= 1;
        ::new ( &GCdKeyCipher ) CipherModule_Blowfish( (const unsigned char*)CD_KEY_MESSAGE_KEY,
            (unsigned short)strlen( CD_KEY_MESSAGE_KEY ) );
        atexit( DestroyCdKeyCipher );
    }
    return &GCdKeyCipher;
}
