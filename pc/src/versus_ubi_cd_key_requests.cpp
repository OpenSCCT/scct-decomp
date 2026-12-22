// versus_ubi_cd_key_requests.cpp -- CCDKeyProcess: the requests it sends to the CD key server
//
// The functions stand in the order of the image: the compiler gives the exception states of an
// object with ExtAlloc::OverrideAllocOperators as its base an extra one the first time a file
// destroys such an object.

#include "versus_ubi_cd_key_client.h"

extern int GCdKeyRequest;       // 0x10c74e88: the number of the last request

// guess: the digest of a kind, 1 is MD5; UbiReleaseHash deletes it.
HashAlgorithm* __stdcall UbiCreateHash( unsigned int Kind );
bool __stdcall UbiReleaseHash( HashAlgorithm* Hash );

// CCDKeyProcess::CCDKeyProcess
CCDKeyProcess::CCDKeyProcess( unsigned short InPort )
{
    KeepAliveTime = 0;
    Activated = 0;
    Authorized = 0;
    Validated = 0;
    Disconnected = 0;
    Port = InPort;
    bKeepAlive = false;
    Servers.clear();
    memset( &Key, 0, sizeof( Key ) );
    memset( &Activation, 0, sizeof( Activation ) );
    Hash = UbiCreateHash( 1 );
    Socket = new CMessageBuffer( InPort );
}

// CCDKeyProcess::~CCDKeyProcess
CCDKeyProcess::~CCDKeyProcess()
{
    delete Socket;
    Socket = 0;
    Requests.clear();
    ChallengeKinds.clear();
    for ( ExtAlloc::map<unsigned long, unsigned char*, _STL::less<unsigned long> >::iterator Id
              = AuthorizationIds.begin();
          Id != AuthorizationIds.end(); ++Id ) {
        delete ( *Id ).second;
    }
    AuthorizationIds.clear();
    for ( ExtAlloc::map<unsigned char*, unsigned long, AuthorizationIdLess>::iterator User
              = Users.begin();
          User != Users.end(); ++User ) {
        delete ( *User ).first;
    }
    Users.clear();
    Servers.clear();
    UbiReleaseHash( Hash );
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
    if ( !Socket->Send() ) {
        return false;
    }
    UbiStartClock();

    UbiAddress From;
    unsigned long InPort;
    clDataList Message;

    while ( UbiGetElapsedTime() < Budget && Socket->Receive( &From, &InPort, &Message ) ) {
        HandleMessage( &From, InPort, Message );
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
    Message.Add( 4 );
    Message.Add( 2 );
    Values.Add( (const char*)AuthorizationId, AuthorizationIdSize );
    Values.Add( Name );
    Message.Add( Values );
    AddAuthorizationId( Request, AuthorizationId );
    AddRequest( Request, 4, Timeout, To, To->Port );
    Socket->Post( To, To->Port, Message );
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
    Message.Add( 6 );
    Message.Add( 1 );
    Values.Add( (const char*)AuthorizationId, AuthorizationIdSize );
    Message.Add( Values );
    Socket->Post( To, To->Port, Message );
    return Request;
}

// CCDKeyProcess::AnswerStatus: answers the server's question about a player.
int CCDKeyProcess::AnswerStatus( const UbiAddress* To, unsigned char* AuthorizationId,
    unsigned long Status )
{
    int Request = TakeUser( AuthorizationId );

    if ( Request == 0 ) {
        return 0;
    }

    clDataList Answer;
    clDataList Values;
    clDataList Message;

    Message.Add( Request );
    Message.Add( 5 );
    Message.Add( 1 );
    Values.Add( (int)Status );
    Answer.Add( 0x26 );
    Answer.Add( Values );
    Message.Add( Answer );
    Socket->Post( To, To->Port, Message );
    return Request;
}
