// versus_ubi_cd_key_message.cpp -- CCDKeyProcess::HandleMessage with the locals its unwind code shows
//
// HandleMessage is recorded from versus_ubi_cd_key_process.cpp, where the search for the request
// is one expression. The unwind section puts its temporaries four bytes further up than that source
// gives. With the two iterators as named locals the function stays the same and the places agree.

#include "versus_ubi_cd_key_process.h"

// CCDKeyProcess::SendDisconnection: tells a server that a user it knows has left.
// Its own record is AnswerStatus in versus_ubi_cd_key_requests.cpp. It stands here too because the
// first function that makes a clDataList decides how the compiler builds the ones after it.
int CCDKeyProcess::SendDisconnection(
    const UbiAddress* To, unsigned char* AuthorizationId, int Reason )
{
    int User = 0;

    User = TakeUser( AuthorizationId );
    if ( User == 0 ) {
        return 0;
    }

    clDataList Fields;
    clDataList Status;
    clDataList Message;

    Message.Add( User );
    Message.Add( RequestStatus );
    Message.Add( 1 );
    Status.Add( Reason );
    Fields.Add( 38 );
    Fields.Add( Status );
    Message.Add( Fields );
    Socket->Post( To->Host, To->Port, Message );
    return User;
}

// CCDKeyProcess::HandleMessage: sends a message that came in to the member for its kind.
bool CCDKeyProcess::HandleMessage( const char* Host, unsigned short InPort, clDataList& Message )
{
    unsigned long Request = 0;
    unsigned short Kind = 0;
    clDataList Fields;
    unsigned char Step = 0;

    if ( !Message.GetNumber( (int*)&Request, 0 ) || !Message.GetNumber( &Kind, 1 )
        || !Message.GetNumber( &Step, 2 ) || !Message.GetList( &Fields, 3 ) ) {
        return false;
    }
    if ( Kind != RequestStatus ) {
        ExtAlloc::map<unsigned long, CdKeyRequest>::iterator End = Requests.end();
        ExtAlloc::map<unsigned long, CdKeyRequest>::iterator Current = Requests.find( Request );

        if ( Current == End ) {
            return true;
        }
    }

    UbiAddress From;

    strncpy( From.Host, Host, sizeof( From.Host ) - 1 );
    From.Port = InPort;
    switch ( Kind ) {
    case RequestChallenge:
        HandleChallenge( Request, &From, Fields );
        break;
    case RequestActivation:
        RemoveRequest( Request );
        HandleActivation( Request, &From, Fields );
        break;
    case RequestAuthorization:
        RemoveRequest( Request );
        HandleAuthorization( Request, &From, Fields );
        break;
    case RequestValidation:
        RemoveRequest( Request );
        HandleValidation( Request, &From, Fields );
        break;
    case RequestStatus:
        HandleDisconnection( Request, &From, Fields );
        break;
    default:
        return false;
    }
    return true;
}
