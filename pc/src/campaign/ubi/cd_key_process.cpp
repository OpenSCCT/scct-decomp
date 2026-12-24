// cd_key_process.cpp -- CCDKeyProcess: the CD key requests and their answers

#include "cd_key_process.h"
#include "crypto_calls.h"
#include "statics.h"
#include "cd_key_processes.h"
#include "pointer_map_range.h"

// Each hands its arguments on to the function of the same task in ubi/cd_key_api.cpp. The
// names are invented.

unsigned __stdcall UbiRequestCdKeyValidation( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId, const char* Name, unsigned short Timeout );
unsigned __stdcall UbiRequestCdKeyActivation( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyText* Key, unsigned short Timeout );
unsigned __stdcall UbiRequestCdKeyAuthorization( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyActivation* Activation, unsigned short Timeout );

// UbiCdKeyValidate
unsigned __stdcall UbiCdKeyValidate( CCDKeyProcess* Process, const UbiAddress* To,
    const unsigned char* AuthorizationId, const char* Name, unsigned short Timeout )
{
    return UbiRequestCdKeyValidation( Process, To, AuthorizationId, Name, Timeout );
}

// UbiCdKeyActivate
unsigned __stdcall UbiCdKeyActivate( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyText* Key, unsigned short Timeout )
{
    return UbiRequestCdKeyActivation( Process, To, Key, Timeout );
}

// UbiCdKeyAuthorize
unsigned __stdcall UbiCdKeyAuthorize( CCDKeyProcess* Process, const UbiAddress* To,
    const CdKeyActivation* Activation, unsigned short Timeout )
{
    return UbiRequestCdKeyAuthorization( Process, To, Activation, Timeout );
}

// Every process that was made is kept in a map that owns it. The names of the functions are
// invented. guess: the two inline helpers are read from how the stack slots are shared,
// as in ubi/crypto_create.cpp.

// CreateMap: makes a map on its first use.
template <class M>
inline void CreateMap( M*& Map )
{
    if ( Map == 0 ) {
        Map = new M;
    }
}

// KeepProcess: enters a process under its own address and gives it back.
template <class M, class T>
inline T* KeepProcess( M*& Map, T* Process )
{
    CreateMap( Map );
    Map->insert( _STL::pair<void* const, T*>( Process, Process ) );
    return Process;
}

// UbiCreateCdKeyProcess: makes a process and puts it into the map of processes.
CCDKeyProcess* __stdcall UbiCreateCdKeyProcess( unsigned short Port )
{
    CCDKeyProcess* Process = new CCDKeyProcess( Port );

    if ( Process == 0 ) {
        return 0;
    }
    return KeepProcess( GCdKeyProcesses, Process );
}

// UbiReleaseCdKeyProcess: deletes one that was handed out, and the map with the last of them.
void __stdcall UbiReleaseCdKeyProcess( CCDKeyProcess* Process )
{
    if ( GCdKeyProcesses != 0 ) {
        GCdKeyProcesses->Erase( Process );
        if ( GCdKeyProcesses->size() == 0 ) {
            delete GCdKeyProcesses;
            GCdKeyProcesses = 0;
        }
    }
}

// UbiReleaseCdKeyProcesses: deletes the map with all of them.
void UbiReleaseCdKeyProcesses()
{
    if ( GCdKeyProcesses != 0 ) {
        delete GCdKeyProcesses;
        GCdKeyProcesses = 0;
    }
}

// UbiHasCdKeySocket: whether the socket of a process could be opened.
unsigned char __stdcall UbiHasCdKeySocket( CCDKeyProcess* Process )
{
    if ( Process != 0 ) {
        return Process->Socket->bOpen;
    }
    return 0;
}

template class clPointerMap<void*, CCDKeyProcess*>;

// The kind of answer that goes with each kind of request.

// CCDKeyProcess::HandleMessage: sends a message that came in to the member for its kind.
bool CCDKeyProcess::HandleMessage( const char* Host, unsigned short InPort, clDataList& Message )
{
    unsigned Request = 0;
    unsigned short Kind = 0;
    clDataList Fields;
    unsigned char Step = 0;

    if ( !Message.GetNumber( (int*)&Request, 0 ) || !Message.GetNumber( &Kind, 1 )
        || !Message.GetNumber( &Step, 2 ) || !Message.GetList( &Fields, 3 ) ) {
        return false;
    }
    if ( Kind != KindStatus ) {
        ExtAlloc::map<unsigned, CdKeyRequest>::iterator End = Requests.end();
        ExtAlloc::map<unsigned, CdKeyRequest>::iterator Current = Requests.find( Request );

        if ( Current == End ) {
            return true;
        }
    }

    UbiAddress From;

    strncpy( From.Host, Host, sizeof( From.Host ) - 1 );
    From.Port = InPort;
    switch ( Kind ) {
    case KindChallenge:
        HandleChallenge( Request, &From, Fields );
        break;
    case KindActivation:
        RemoveRequest( Request );
        HandleActivation( Request, &From, Fields );
        break;
    case KindAuthorization:
        RemoveRequest( Request );
        HandleAuthorization( Request, &From, Fields );
        break;
    case KindValidation:
        RemoveRequest( Request );
        HandleValidation( Request, &From, Fields );
        break;
    case KindStatus:
        HandleStatusQuestion( Request, &From, Fields );
        break;
    default:
        return false;
    }
    return true;
}

// CCDKeyProcess::HandleActivation: passes the answer to an activation request on.
void CCDKeyProcess::HandleActivation(
    unsigned Request, const UbiAddress* From, clDataList& Message )
{
    unsigned char Answer = 0;
    unsigned short Error = 0;
    clDataList Fields;
    unsigned char ActivationId[ActivationIdSize];
    unsigned char GlobalId[ActivationIdSize];
    CdKeyResult Result;

    Result.Request = Request;
    Result.Error = 0;
    memset( ActivationId, 0, sizeof( ActivationId ) );
    memset( GlobalId, 0, sizeof( GlobalId ) );
    if ( !Message.GetNumber( &Answer, 0 ) || !Message.GetList( &Fields, 1 ) ) {
        return;
    }
    if ( Answer == AnswerFailure ) {
        Result.bSuccess = false;
        Fields.GetNumber( &Error, 0 );
        Result.Error = Error;
        OnActivation( Result, From, ActivationId, GlobalId );
    } else {
        unsigned Size = ActivationIdSize;

        if ( !Fields.GetBytes( ActivationId, Size, 0 ) || !Fields.GetBytes( GlobalId, Size, 1 ) ) {
            Result.Error = ErrorBadAnswer;
            Result.bSuccess = false;
            OnActivation( Result, From, ActivationId, GlobalId );
            return;
        }
        Result.bSuccess = true;
        OnActivation( Result, From, ActivationId, GlobalId );
    }
}

// CCDKeyProcess::HandleAuthorization: passes the answer to an authorization request on.
void CCDKeyProcess::HandleAuthorization(
    unsigned Request, const UbiAddress* From, clDataList& Message )
{
    unsigned char Answer = 0;
    unsigned short Error = 0;
    clDataList Fields;
    unsigned char AuthorizationId[AuthorizationIdSize];
    CdKeyResult Result;

    Result.Request = Request;
    memset( AuthorizationId, 0, sizeof( AuthorizationId ) );
    Result.Error = 0;
    if ( !Message.GetNumber( &Answer, 0 ) || !Message.GetList( &Fields, 1 ) ) {
        return;
    }
    if ( Answer == AnswerFailure ) {
        Result.bSuccess = false;
        Fields.GetNumber( &Error, 0 );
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
    unsigned Request, const UbiAddress* From, clDataList& Message )
{
    unsigned char Answer = 0;
    unsigned short Error = 0;
    clDataList Fields;
    unsigned char AuthorizationId[AuthorizationIdSize];
    unsigned char GlobalId[16];
    CdKeyResult Result;

    Result.Request = Request;
    Result.Error = 0;
    memset( AuthorizationId, 0, sizeof( AuthorizationId ) );
    memset( GlobalId, 0, sizeof( GlobalId ) );
    if ( !TakeAuthorizationId( Request, AuthorizationId ) ) {
        Result.bSuccess = false;
        Result.Error = ErrorBadAnswer;
        OnValidation( Result, From, AuthorizationId, 0, GlobalId );
    }
    if ( !Message.GetNumber( &Answer, 0 ) || !Message.GetList( &Fields, 1 ) ) {
        Result.bSuccess = false;
        Result.Error = ErrorBadAnswer;
        OnValidation( Result, From, AuthorizationId, 0, GlobalId );
    }
    Servers.insert(
        _STL::pair<const clDataText, unsigned short>( clDataText( From->Host ), From->Port ) );
    bKeepAlive = true;
    if ( Answer == AnswerFailure ) {
        Result.bSuccess = false;
        Fields.GetNumber( &Error, 0 );
        Result.Error = Error;
        OnValidation( Result, From, AuthorizationId, 0, GlobalId );
    } else {
        int Status = 0;

        if ( !Fields.GetNumber( &Status, 0 ) || !Fields.GetBytes( GlobalId, sizeof( GlobalId ),
            1 ) ) {
            Result.bSuccess = false;
            Result.Error = ErrorBadAnswer;
            OnValidation( Result, From, AuthorizationId, 0, GlobalId );
        }
        Result.bSuccess = true;
        OnValidation( Result, From, AuthorizationId, Status, GlobalId );
    }
}

// CCDKeyProcess::HandleStatusQuestion: a server asks how far the check of a player has come.
void CCDKeyProcess::HandleStatusQuestion(
    unsigned Request, const UbiAddress* From, clDataList& Message )
{
    clDataList Fields;
    unsigned char AuthorizationId[AuthorizationIdSize];

    memset( AuthorizationId, 0, sizeof( AuthorizationId ) );
    if ( !Message.GetBytes( AuthorizationId, sizeof( AuthorizationId ), 0 ) ) {
        SendFailure( From, Request, KindStatus, ErrorBadAnswer );
        return;
    }
    AddStatusRequest( Request, AuthorizationId );
    OnStatusQuestion( From, AuthorizationId );
}

// CCDKeyProcess::SendChallenge: asks the server for a challenge.
void CCDKeyProcess::SendChallenge(
    unsigned Request, const UbiAddress* To, unsigned short Kind, unsigned short Timeout )
{
    clDataList Fields;
    clDataList Message;

    Message.Add( Request );
    Message.Add( KindChallenge );
    Message.Add( KindChallenge );
    Message.Add( Fields );
    AddRequest( Request, Kind, Timeout, To->Host, To->Port );
    Socket->Post( To->Host, To->Port, Message );
}

// CCDKeyProcess::SendActivation: asks the server to activate the key.
void CCDKeyProcess::SendActivation( unsigned Request, const UbiAddress* To,
    const unsigned char* KeyDigest, const unsigned char* ChallengeDigest )
{
    clDataList Fields;
    clDataList Message;

    Message.Add( Request );
    Message.Add( KindActivation );
    Message.Add( 2 );
    Fields.Add( (const char*)KeyDigest, 20 );
    Fields.Add( (const char*)ChallengeDigest, 20 );
    Message.Add( Fields );
    OnSent( Request );
    Socket->Post( To->Host, To->Port, Message );
}

// CCDKeyProcess::SendAuthorization: asks the server for an authorization id.
void CCDKeyProcess::SendAuthorization( unsigned Request, const UbiAddress* To,
    const unsigned char* ActivationId, const unsigned char* ChallengeDigest )
{
    clDataList Fields;
    clDataList Message;

    Message.Add( Request );
    Message.Add( KindAuthorization );
    Message.Add( 1 );
    Fields.Add( (const char*)ActivationId, ActivationIdSize );
    Fields.Add( (const char*)ChallengeDigest, 20 );
    Message.Add( Fields );
    OnSent( Request );
    Socket->Post( To->Host, To->Port, Message );
}

// CCDKeyProcess::AddRequest: starts the clock for a request.
void CCDKeyProcess::AddRequest( unsigned Request, unsigned short Kind, unsigned short Timeout,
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
void CCDKeyProcess::RemoveRequest( unsigned Request )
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
    ExtAlloc::map<unsigned, CdKeyRequest>::iterator Current = Requests.begin();
    clDataList Answer;
    clDataList Fields;

    Fields.Add( 1 );
    Answer.Add( AnswerFailure );
    Answer.Add( Fields );

    UbiAddress From;

    memset( From.Host, 0, sizeof( From.Host ) );
    From.Port = 0;
    while ( Current != Requests.end() ) {
        if ( Current->second.Timeout != 0
            && difftime( Now, Current->second.SentTime ) > Current->second.Timeout ) {
            const CdKeyRequest& Entry = Current->second;

            strcpy( From.Host, Entry.Host.c_str() );
            From.Port = Entry.Port;
            switch ( Entry.Kind ) {
            case KindChallenge:
                HandleChallenge( Current->first, &From, Answer );
                break;
            case KindActivation:
                HandleActivation( Current->first, &From, Answer );
                break;
            case KindAuthorization:
                HandleAuthorization( Current->first, &From, Answer );
                break;
            case KindValidation:
                HandleValidation( Current->first, &From, Answer );
                break;
            }

            ExtAlloc::map<unsigned, CdKeyRequest>::iterator Expired = Current;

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

        Message.Add( 0 );
        Message.Add( KindKeepAlive );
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
unsigned short CCDKeyProcess::TakeChallengeKind( unsigned Request )
{
    ExtAlloc::map<unsigned, unsigned short>::iterator Found = ChallengeKinds.find( Request );

    if ( Found == ChallengeKinds.end() ) {
        return 0;
    }

    unsigned short Kind = Found->second;

    ChallengeKinds.erase( Found );
    return Kind;
}

// CCDKeyProcess::AddChallengeKind: remembers what a challenge is asked for.
void CCDKeyProcess::AddChallengeKind( unsigned Request, unsigned short Kind )
{
    ChallengeKinds.insert( _STL::pair<const unsigned, unsigned short>( Request, Kind ) );
}

// CCDKeyProcess::TakeAuthorizationId: the authorization id a request carried; forgets it.
bool CCDKeyProcess::TakeAuthorizationId( unsigned Request, unsigned char* AuthorizationId )
{
    ExtAlloc::map<unsigned, unsigned char*>::iterator Found =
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
    unsigned Request, const unsigned char* AuthorizationId )
{
    unsigned char* Copy = (unsigned char*)UbiAllocate( AuthorizationIdSize );

    if ( AuthorizationIds .insert( _STL::pair<const unsigned, unsigned char*>( Request,
            Copy ) ) .second ) {
        memcpy( Copy, AuthorizationId, AuthorizationIdSize );
    } else {
        UbiRelease( Copy );
    }
}

// CCDKeyProcess::TakeStatusRequest: the request that asked about an authorization id; forgets it.
unsigned CCDKeyProcess::TakeStatusRequest( unsigned char* AuthorizationId )
{
    unsigned Request = 0;
    ExtAlloc::map<unsigned char*, unsigned, AuthorizationIdLess>::iterator Found =
        StatusRequests.find( AuthorizationId );

    if ( Found != StatusRequests.end() ) {
        unsigned char* Copy = Found->first;

        Request = Found->second;
        ::operator delete( Copy );
        StatusRequests.erase( Found );
    }
    return Request;
}

// CCDKeyProcess::AddStatusRequest: remembers which request asked about an authorization id.
void CCDKeyProcess::AddStatusRequest( unsigned Request, const unsigned char* AuthorizationId )
{
    unsigned char* Copy = (unsigned char*)UbiAllocate( AuthorizationIdSize );

    memcpy( Copy, AuthorizationId, AuthorizationIdSize );
    if ( !StatusRequests.insert( _STL::pair<unsigned char* const, unsigned>( Copy,
        Request ) ).second ) {
        UbiRelease( Copy );
    }
}

// CCDKeyProcess::SendFailure: refuses a request that came in.
void CCDKeyProcess::SendFailure(
    const UbiAddress* To, unsigned Request, unsigned short Kind, unsigned short Error )
{
    clDataList Answer;
    clDataList Fields;
    clDataList Message;

    Message.Add( Request );
    Message.Add( Kind );
    Message.Add( AnswerKinds[Kind] );
    Fields.Add( Error );
    Answer.Add( AnswerFailure );
    Answer.Add( Fields );
    Message.Add( Answer );
    Socket->Post( To->Host, To->Port, Message );
}

// CCDKeyProcess::Hash: the digest of two pieces of data, one after the other.
bool CCDKeyProcess::Hash( const void* First, unsigned FirstSize, const void* Second,
    unsigned SecondSize, unsigned char* Digest )
{
    bool bDone = true;

    UbiCrypto::ResetHash( Hasher );
    if ( !UbiCrypto::UpdateHash( Hasher, (const unsigned char*)First, FirstSize, 1 )
        || !UbiCrypto::UpdateHash( Hasher, (const unsigned char*)Second, SecondSize, 1 )
        || !UbiCrypto::FinishHash( Hasher, Digest ) ) {
        bDone = false;
    }
    UbiCrypto::ResetHash( Hasher );
    return bDone;
}

// CCDKeyProcess::SetActivationCallback
void CCDKeyProcess::SetActivationCallback( ActivationCallback InCallback )
{
    Activated = InCallback;
}

// CCDKeyProcess::SetAuthorizationCallback
void CCDKeyProcess::SetAuthorizationCallback( AuthorizationCallback InCallback )
{
    Authorized = InCallback;
}

// CCDKeyProcess::SetValidationCallback
void CCDKeyProcess::SetValidationCallback( ValidationCallback InCallback )
{
    Validated = InCallback;
}

// CCDKeyProcess::SetStatusCallback
void CCDKeyProcess::SetStatusCallback( StatusCallback InCallback )
{
    StatusAsked = InCallback;
}

// CCDKeyProcess::OnActivation and its siblings: call the caller's callbacks when there are any.
void CCDKeyProcess::OnActivation( const CdKeyResult& Result, const UbiAddress* From,
    const unsigned char* ActivationId, const unsigned char* GlobalId )
{
    if ( Activated ) {
        Activated( Result, From, ActivationId, GlobalId );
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
    const unsigned char* AuthorizationId, int Status, const unsigned char* GlobalId )
{
    if ( Validated ) {
        Validated( Result, From, AuthorizationId, Status, GlobalId );
    }
}

void CCDKeyProcess::OnStatusQuestion( const UbiAddress* From, const unsigned char* AuthorizationId )
{
    if ( StatusAsked ) {
        StatusAsked( From, AuthorizationId );
    }
}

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

typedef ExtAlloc::map<unsigned, unsigned short, _STL::less<unsigned> > ChallengeKindMap;
typedef ExtAlloc::map<unsigned char*, unsigned, AuthorizationIdLess> StatusRequestMap;

bool AddStatusRequest( StatusRequestMap& Requests, const StatusRequestMap::value_type& Request )
{
    return Requests.insert( Request ).second;
}
