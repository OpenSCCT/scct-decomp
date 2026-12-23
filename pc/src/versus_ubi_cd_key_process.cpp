// versus_ubi_cd_key_process.cpp -- CCDKeyProcess: the CD key requests and their answers

#include "versus_ubi_cd_key_process.h"

namespace _STL {
    // FAKEMATCH: the original is _Rb_global::_Rotate_right itself. The program expands it at one
    // place of _Rb_tree::_M_insert for this map where the compiler calls it.
    __forceinline void __cdecl RotateRight(
        _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root )
    {
        _Rb_tree_node_base* Child = Node->_M_left;

        Node->_M_left = Child->_M_right;
        if ( Child->_M_right != 0 ) {
            Child->_M_right->_M_parent = Node;
        }
        Child->_M_parent = Node->_M_parent;
        if ( Node == Root ) {
            Root = Child;
        } else if ( Node == Node->_M_parent->_M_right ) {
            Node->_M_parent->_M_right = Child;
        } else {
            Node->_M_parent->_M_left = Child;
        }
        Child->_M_right = Node;
        Node->_M_parent = Child;
    }

    // FAKEMATCH: the original is the header's _Rb_global::_Rebalance; only the call of RotateRight
    // differs.
    template <>
    inline void __cdecl _Rb_global<bool>::_Rebalance(
        _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root )
    {
        Node->_M_color = _S_rb_tree_red;
        while ( Node != Root && Node->_M_parent->_M_color == _S_rb_tree_red ) {
            if ( Node->_M_parent == Node->_M_parent->_M_parent->_M_left ) {
                _Rb_tree_node_base* Uncle = Node->_M_parent->_M_parent->_M_right;

                if ( Uncle && Uncle->_M_color == _S_rb_tree_red ) {
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Uncle->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    Node = Node->_M_parent->_M_parent;
                } else {
                    if ( Node == Node->_M_parent->_M_right ) {
                        Node = Node->_M_parent;
                        _Rotate_left( Node, Root );
                    }
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    RotateRight( Node->_M_parent->_M_parent, Root );
                }
            } else {
                _Rb_tree_node_base* Uncle = Node->_M_parent->_M_parent->_M_left;

                if ( Uncle && Uncle->_M_color == _S_rb_tree_red ) {
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Uncle->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    Node = Node->_M_parent->_M_parent;
                } else {
                    if ( Node == Node->_M_parent->_M_left ) {
                        Node = Node->_M_parent;
                        _Rotate_right( Node, Root );
                    }
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    _Rotate_left( Node->_M_parent->_M_parent, Root );
                }
            }
        }
        Root->_M_color = _S_rb_tree_black;
    }
}

// The kind of answer that goes with each kind of request.
extern const unsigned char AnswerKinds[];

// CCDKeyProcess::SendDisconnection: tells a server that a user it knows has left.
// Its own record is AnswerStatus in versus_ubi_cd_key_requests.cpp. It stands here too because the
// first function that makes a clDataList decides how the compiler builds the ones after it.
unsigned long CCDKeyProcess::SendDisconnection(
    const UbiAddress* To, unsigned char* AuthorizationId, unsigned long Reason )
{
    unsigned long User = 0;

    User = TakeUser( AuthorizationId );
    if ( User == 0 ) {
        return 0;
    }

    clDataList Fields;
    clDataList Status;
    clDataList Message;

    Message.AddNumber( User );
    Message.AddNumber( RequestStatus );
    Message.AddNumber( 1 );
    Status.AddNumber( Reason );
    Fields.AddNumber( 38 );
    Fields.AddList( Status );
    Message.AddList( Fields );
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

    if ( !Message.GetLong( Request, 0 ) || !Message.GetShort( Kind, 1 )
        || !Message.GetByte( Step, 2 ) || !Message.GetList( Fields, 3 ) ) {
        return false;
    }
    if ( Kind != RequestStatus && Requests.find( Request ) == Requests.end() ) {
        return true;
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

// CCDKeyProcess::HandleActivation: passes the answer to an activation request on.
void CCDKeyProcess::HandleActivation(
    unsigned long Request, const UbiAddress* From, clDataList& Message )
{
    unsigned char Answer = 0;
    unsigned short Error = 0;
    clDataList Fields;
    unsigned char First[ActivationIdSize];
    unsigned char Second[ActivationIdSize];
    CdKeyResult Result;

    Result.Request = Request;
    Result.Error = 0;
    memset( First, 0, sizeof( First ) );
    memset( Second, 0, sizeof( Second ) );
    if ( !Message.GetByte( Answer, 0 ) || !Message.GetList( Fields, 1 ) ) {
        return;
    }
    if ( Answer == AnswerFailure ) {
        Result.bSuccess = false;
        Fields.GetShort( Error, 0 );
        Result.Error = Error;
        OnActivation( Result, From, First, Second );
    } else {
        if ( !Fields.GetBytes( First, sizeof( First ), 0 )
            || !Fields.GetBytes( Second, sizeof( Second ), 1 ) ) {
            Result.Error = ErrorBadAnswer;
            Result.bSuccess = false;
            OnActivation( Result, From, First, Second );
            return;
        }
        Result.bSuccess = true;
        OnActivation( Result, From, First, Second );
    }
}

// CCDKeyProcess::HandleAuthorization: passes the answer to an authorization request on.
void CCDKeyProcess::HandleAuthorization(
    unsigned long Request, const UbiAddress* From, clDataList& Message )
{
    unsigned char Answer = 0;
    unsigned short Error = 0;
    clDataList Fields;
    unsigned char AuthorizationId[AuthorizationIdSize];
    CdKeyResult Result;

    Result.Request = Request;
    memset( AuthorizationId, 0, sizeof( AuthorizationId ) );
    Result.Error = 0;
    if ( !Message.GetByte( Answer, 0 ) || !Message.GetList( Fields, 1 ) ) {
        return;
    }
    if ( Answer == AnswerFailure ) {
        Result.bSuccess = false;
        Fields.GetShort( Error, 0 );
        Result.Error = Error;
        OnAuthorization( Result, From, AuthorizationId );
    } else {
        if ( !Fields.GetBytes( AuthorizationId, sizeof( AuthorizationId ), 0 ) ) {
            Result.Error = ErrorBadAnswer;
            Result.bSuccess = false;
            OnAuthorization( Result, From, AuthorizationId );
            return;
        }
        Result.bSuccess = true;
        OnAuthorization( Result, From, AuthorizationId );
    }
}

// CCDKeyProcess::HandleValidation: remembers the server to keep alive and passes the answer on.
void CCDKeyProcess::HandleValidation(
    unsigned long Request, const UbiAddress* From, clDataList& Message )
{
    unsigned char Answer = 0;
    unsigned short Error = 0;
    clDataList Fields;
    unsigned char AuthorizationId[AuthorizationIdSize];
    unsigned char Digest[16];
    CdKeyResult Result;

    Result.Request = Request;
    Result.Error = 0;
    memset( AuthorizationId, 0, sizeof( AuthorizationId ) );
    memset( Digest, 0, sizeof( Digest ) );
    if ( !TakeAuthorizationId( Request, AuthorizationId ) ) {
        Result.bSuccess = false;
        Result.Error = ErrorBadAnswer;
        OnValidation( Result, From, AuthorizationId, 0, Digest );
    }
    if ( !Message.GetByte( Answer, 0 ) || !Message.GetList( Fields, 1 ) ) {
        Result.bSuccess = false;
        Result.Error = ErrorBadAnswer;
        OnValidation( Result, From, AuthorizationId, 0, Digest );
    }
    Servers.insert(
        _STL::pair<const clDataText, unsigned short>( clDataText( From->Host ), From->Port ) );
    bKeepAlive = true;
    if ( Answer == AnswerFailure ) {
        Result.bSuccess = false;
        Fields.GetShort( Error, 0 );
        Result.Error = Error;
        OnValidation( Result, From, AuthorizationId, 0, Digest );
    } else {
        unsigned long User = 0;

        if ( !Fields.GetLong( User, 0 ) || !Fields.GetBytes( Digest, sizeof( Digest ), 1 ) ) {
            Result.bSuccess = false;
            Result.Error = ErrorBadAnswer;
            OnValidation( Result, From, AuthorizationId, 0, Digest );
        }
        Result.bSuccess = true;
        OnValidation( Result, From, AuthorizationId, User, Digest );
    }
}

// CCDKeyProcess::HandleDisconnection: a server asks whether a player has gone.
void CCDKeyProcess::HandleDisconnection(
    unsigned long Request, const UbiAddress* From, clDataList& Message )
{
    clDataList Fields;
    unsigned char AuthorizationId[AuthorizationIdSize];

    memset( AuthorizationId, 0, sizeof( AuthorizationId ) );
    if ( !Message.GetBytes( AuthorizationId, sizeof( AuthorizationId ), 0 ) ) {
        SendFailure( From, Request, RequestStatus, ErrorBadAnswer );
        return;
    }
    AddUser( Request, AuthorizationId );
    OnDisconnection( From, AuthorizationId );
}

// CCDKeyProcess::SendChallenge: asks the server for a challenge.
void CCDKeyProcess::SendChallenge(
    unsigned long Request, const UbiAddress* To, unsigned short Kind, unsigned short Timeout )
{
    clDataList Fields;
    clDataList Message;

    Message.AddNumber( Request );
    Message.AddNumber( RequestChallenge );
    Message.AddNumber( RequestChallenge );
    Message.AddList( Fields );
    AddRequest( Request, Kind, Timeout, To->Host, To->Port );
    Socket->Post( To->Host, To->Port, Message );
}

// CCDKeyProcess::SendActivation: asks the server to activate the key.
void CCDKeyProcess::SendActivation( unsigned long Request, const UbiAddress* To,
    const unsigned char* unk_arg3, const unsigned char* unk_arg4 )
{
    clDataList Fields;
    clDataList Message;

    Message.AddNumber( Request );
    Message.AddNumber( RequestActivation );
    Message.AddNumber( 2 );
    Fields.AddBytes( unk_arg3, 20 );
    Fields.AddBytes( unk_arg4, 20 );
    Message.AddList( Fields );
    OnSent( Request );
    Socket->Post( To->Host, To->Port, Message );
}

// CCDKeyProcess::SendAuthorization: asks the server for an authorization id.
void CCDKeyProcess::SendAuthorization( unsigned long Request, const UbiAddress* To,
    const unsigned char* ActivationId, const unsigned char* unk_arg4 )
{
    clDataList Fields;
    clDataList Message;

    Message.AddNumber( Request );
    Message.AddNumber( RequestAuthorization );
    Message.AddNumber( 1 );
    Fields.AddBytes( ActivationId, ActivationIdSize );
    Fields.AddBytes( unk_arg4, 20 );
    Message.AddList( Fields );
    OnSent( Request );
    Socket->Post( To->Host, To->Port, Message );
}

// CCDKeyProcess::AddRequest: starts the clock for a request.
void CCDKeyProcess::AddRequest( unsigned long Request, unsigned short Kind, unsigned short Timeout,
    const char* Host, unsigned short Port )
{
    CdKeyRequest Entry;

    Entry.SentTime = time( 0 );
    Entry.Kind = Kind;
    Entry.Timeout = Timeout;
    Entry.Host = Host;
    Entry.Port = Port;
    Requests.insert( _STL::make_pair( Request, Entry ) );
}

// CCDKeyProcess::RemoveRequest: forgets a request.
void CCDKeyProcess::RemoveRequest( unsigned long Request )
{
    Requests.erase( Request );
}

// CCDKeyProcess::CheckTimeouts: fails every request whose answer is overdue.
void CCDKeyProcess::CheckTimeouts()
{
    if ( Requests.empty() ) {
        return;
    }

    long Now = time( 0 );
    ExtAlloc::map<unsigned long, CdKeyRequest>::iterator Current = Requests.begin();
    clDataList Answer;
    clDataList Fields;

    Fields.AddNumber( 1 );
    Answer.AddNumber( AnswerFailure );
    Answer.AddList( Fields );

    UbiAddress From;

    memset( From.Host, 0, sizeof( From.Host ) );
    From.Port = 0;
    while ( Current != Requests.end() ) {
        if ( Current->second.Timeout != 0
            && difftime( Now, Current->second.SentTime ) > Current->second.Timeout ) {
            strcpy( From.Host, Current->second.Host.c_str() );
            From.Port = Current->second.Port;
            switch ( Current->second.Kind ) {
            case RequestChallenge:
                HandleChallenge( Current->first, &From, Answer );
                break;
            case RequestActivation:
                HandleActivation( Current->first, &From, Answer );
                break;
            case RequestAuthorization:
                HandleAuthorization( Current->first, &From, Answer );
                break;
            case RequestValidation:
                HandleValidation( Current->first, &From, Answer );
                break;
            }

            ExtAlloc::map<unsigned long, CdKeyRequest>::iterator Expired = Current;

            ++Current;
            RemoveRequest( Expired->first );
        } else {
            Current++;
        }
    }
}

// CCDKeyProcess::SendKeepAlives: tells every server, every 25 seconds, that the game still runs.
void CCDKeyProcess::SendKeepAlives()
{
    ExtAlloc::map<clDataText, unsigned short>::iterator Current = Servers.begin();

    if ( Current == Servers.end() ) {
        return;
    }

    long Now = time( 0 );

    if ( difftime( Now, KeepAliveTime ) > 25.0 ) {
        KeepAliveTime = Now;

        clDataList Message;

        Message.AddNumber( 0 );
        Message.AddNumber( RequestKeepAlive );
        while ( Current != Servers.end() ) {
            char Host[128];

            memset( Host, 0, sizeof( Host ) );
            strncpy( Host, Current->first.c_str(), sizeof( Host ) - 1 );
            Socket->Post( Host, Current->second, Message );
            ++Current;
        }
    }
}

// CCDKeyProcess::TakeChallengeKind: what a challenge was asked for; forgets it.
unsigned short CCDKeyProcess::TakeChallengeKind( unsigned long Request )
{
    ExtAlloc::map<unsigned long, unsigned short>::iterator Found = ChallengeKinds.find( Request );

    if ( Found == ChallengeKinds.end() ) {
        return 0;
    }

    unsigned short Kind = Found->second;

    ChallengeKinds.erase( Found );
    return Kind;
}

// CCDKeyProcess::AddChallengeKind: remembers what a challenge is asked for.
void CCDKeyProcess::AddChallengeKind( unsigned long Request, unsigned short Kind )
{
    ChallengeKinds.insert( _STL::pair<const unsigned long, unsigned short>( Request, Kind ) );
}

// CCDKeyProcess::TakeAuthorizationId: the authorization id a request carried; forgets it.
bool CCDKeyProcess::TakeAuthorizationId( unsigned long Request, unsigned char* AuthorizationId )
{
    ExtAlloc::map<unsigned long, unsigned char*>::iterator Found =
        AuthorizationIds.find( Request );

    if ( Found == AuthorizationIds.end() ) {
        return false;
    }
    memcpy( AuthorizationId, Found->second, AuthorizationIdSize );
    UbiRelease( Found->second );
    AuthorizationIds.erase( Found );
    return true;
}

// CCDKeyProcess::AddAuthorizationId: remembers the authorization id a request carries.
void CCDKeyProcess::AddAuthorizationId(
    unsigned long Request, const unsigned char* AuthorizationId )
{
    unsigned char* Copy = (unsigned char*)UbiAllocate( AuthorizationIdSize );

    if ( AuthorizationIds
             .insert( _STL::pair<const unsigned long, unsigned char*>( Request, Copy ) )
             .second ) {
        memcpy( Copy, AuthorizationId, AuthorizationIdSize );
    } else {
        UbiRelease( Copy );
    }
}

// CCDKeyProcess::TakeUser: the request that asked about an authorization id; forgets it.
unsigned long CCDKeyProcess::TakeUser( unsigned char* AuthorizationId )
{
    unsigned long User = 0;
    ExtAlloc::map<unsigned char*, unsigned long, AuthorizationIdLess>::iterator Found =
        Users.find( AuthorizationId );

    if ( Found != Users.end() ) {
        unsigned char* Copy = Found->first;

        User = Found->second;
        ::operator delete( Copy );
        Users.erase( Found );
    }
    return User;
}

// CCDKeyProcess::AddUser: remembers which request asked about an authorization id.
void CCDKeyProcess::AddUser( unsigned long User, const unsigned char* AuthorizationId )
{
    unsigned char* Copy = (unsigned char*)UbiAllocate( AuthorizationIdSize );

    memcpy( Copy, AuthorizationId, AuthorizationIdSize );
    if ( !Users.insert( _STL::pair<unsigned char* const, unsigned long>( Copy, User ) ).second ) {
        UbiRelease( Copy );
    }
}

// CCDKeyProcess::SendFailure: refuses a request that came in.
void CCDKeyProcess::SendFailure(
    const UbiAddress* To, unsigned long Request, unsigned short Kind, unsigned short Error )
{
    clDataList Answer;
    clDataList Fields;
    clDataList Message;

    Message.AddNumber( Request );
    Message.AddNumber( Kind );
    Message.AddNumber( AnswerKinds[Kind] );
    Fields.AddNumber( Error );
    Answer.AddNumber( AnswerFailure );
    Answer.AddList( Fields );
    Message.AddList( Answer );
    Socket->Post( To->Host, To->Port, Message );
}

// CCDKeyProcess::Hash: the digest of two pieces of data, one after the other.
bool CCDKeyProcess::Hash( const void* First, unsigned FirstSize, const void* Second,
    unsigned SecondSize, unsigned char* Digest )
{
    bool bDone = true;

    BeginHash( HashState );
    if ( !AddToHash( HashState, First, FirstSize, 1 )
        || !AddToHash( HashState, Second, SecondSize, 1 ) || !FinishHash( HashState, Digest ) ) {
        bDone = false;
    }
    EndHash( HashState );
    return bDone;
}

// CCDKeyProcess::OnActivation and its siblings: call the caller's callbacks when there are any.
void CCDKeyProcess::OnActivation( const CdKeyResult& Result, const UbiAddress* From,
    const unsigned char* unk_arg3, const unsigned char* unk_arg4 )
{
    if ( Activated ) {
        Activated( Result, From, unk_arg3, unk_arg4 );
    }
}

void CCDKeyProcess::OnAuthorization(
    const CdKeyResult& Result, const UbiAddress* From, const unsigned char* AuthorizationId )
{
    if ( Authorized ) {
        Authorized( Result, From, AuthorizationId );
    }
}

void CCDKeyProcess::OnValidation( const CdKeyResult& Result, const UbiAddress* From,
    const unsigned char* AuthorizationId, unsigned long User, const unsigned char* unk_arg5 )
{
    if ( Validated ) {
        Validated( Result, From, AuthorizationId, User, unk_arg5 );
    }
}

void CCDKeyProcess::OnDisconnection( const UbiAddress* From, const unsigned char* AuthorizationId )
{
    if ( Disconnected ) {
        Disconnected( From, AuthorizationId );
    }
}
