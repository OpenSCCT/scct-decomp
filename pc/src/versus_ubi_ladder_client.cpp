// versus_ubi_ladder_client.cpp -- the requests to the ubi.com ladder service

#include "versus_ubi_ladder_client.h"

extern "C" long __cdecl time( long* Out );

namespace _STL {
    template <class T1, class T2>
    inline pair<T1, T2> make_pair( const T1& First, const T2& Second )
    {
        return pair<T1, T2>( First, Second );
    }
}

namespace _STL {
    // Rb_global::increment: the next node in order.
    template <class Dummy>
    Rb_tree_node_base* __cdecl Rb_global<Dummy>::increment( Rb_tree_node_base* Node )
    {
        if ( Node->Right != 0 ) {
            Node = Node->Right;
            while ( Node->Left != 0 ) {
                Node = Node->Left;
            }
        } else {
            Rb_tree_node_base* Parent = Node->Parent;

            while ( Node == Parent->Right ) {
                Node = Parent;
                Parent = Parent->Parent;
            }
            // A one-node tree whose root is the leftmost node has already come to the header.
            if ( Node->Right != Parent ) {
                Node = Parent;
            }
        }
        return Node;
    }
}

// LadderClient::AskService: asks the router for the ladder service unless it is already connected.
bool LadderClient::AskService()
{
    if ( Proxy == 0 ) {
        return false;
    }
    if ( !Proxy->IsConnected( "ladderquery", 0, 0 ) ) {
        clDataList Data;
        clDataList Message;

        Data.Add( "ladderquery" );
        Data.Add( 0 );
        Data.Add( 0 );
        Message.Add( 1 );
        Message.Add( Data );
        Router->Send( 0xcc, 1, Message );
    }
    return true;
}

// LadderClient::Connect: connects to the ladder service.
bool LadderClient::Connect()
{
    if ( !IsProxyReady() ) {
        return false;
    }
    Proxy->Connect( "ladderquery", 0, 0 );
    State = StateStart;
    return true;
}

// LadderClient::OnService: the router has found the ladder service, or the waiting requests fail.
void LadderClient::OnService( unsigned char Result, int Error )
{
    if ( Result == ResultOk ) {
        State = StateReady;
        return;
    }
    State = StateStart;
    if ( Waiting.size() != 0 ) {
        clPointerMap<unsigned int, clDataList*>::iterator Current;

        for ( Current = Waiting.begin(); Current != Waiting.end(); ++Current ) {
            Callbacks->OnAnswer( ResultFailed, ErrorDisconnected, ( *Current ).first );
        }
        Waiting.RemoveAll();
    }
}

// LadderClient::FailRequests: reports every waiting and every sent request as disconnected.
void LadderClient::FailRequests()
{
    State = StateStart;
    if ( Waiting.size() != 0 ) {
        clPointerMap<unsigned int, clDataList*>::iterator Current;

        for ( Current = Waiting.begin(); Current != Waiting.end(); ++Current ) {
            Callbacks->OnAnswer( ResultFailed, ErrorDisconnected, ( *Current ).first );
        }
        Waiting.RemoveAll();
    }
    if ( Sent.size() != 0 ) {
        ExtAlloc::map<unsigned int, unsigned int, _STL::less<unsigned int> >::iterator Current;

        for ( Current = Sent.begin(); Current != Sent.end(); ++Current ) {
            Callbacks->OnAnswer( ResultFailed, ErrorDisconnected, ( *Current ).second );
        }
        Sent.clear();
    }
}

// LadderClient::Reset: forgets the request, what waits and the results, and connects again.
bool LadderClient::Reset()
{
    if ( Request != 0 ) {
        delete Request;
        Request = 0;
    }
    Waiting.RemoveAll();
    Results.RemoveAll();
    Connect();
    return true;
}

// LadderClient::SendRequest: sends the request, or keeps it until the service is there; the number
// of the request, 0 when it cannot be kept.
int LadderClient::SendRequest()
{
    ++LastRequestId;
    LastSendTime = time( 0 );

    clDataList Message;
    clDataList Query;
    clDataList Range;
    clDataList Filters;
    clDataList Fields;
    clDataList Group;
    clDataList Texts;
    char Name[CLadderRequest::NameSize + 1];
    char GroupName[CLadderRequest::TextSize + 1];
    unsigned int i;

    Request->GetName( Name );
    if ( GetFlags( Request ) & 4 ) {
        char** FieldNames = GetFields( Request );

        for ( i = 0; i < GetFieldCount( Request ); i++ ) {
            Fields.Add( FieldNames[i] );
        }
    }
    if ( GetFlags( Request ) & 1 ) {
        Request->GetGroup( GroupName );
        Group.Add( GroupName );
        Group.Add( GetUnkC9( Request ) );
    }
    if ( GetFlags( Request ) & 2 ) {
        char** Blocks = GetTexts( Request );

        for ( i = 0; i < GetTextCount( Request ); i++ ) {
            Texts.Add( Blocks[i], 0x8c );
        }
    }
    Filters.Add( Fields );
    Filters.Add( Group );
    Filters.Add( Texts );
    Query.Add( GetKind( Request ) );
    switch ( GetKind( Request ) ) {
    case 0:
        Range.Add( GetFirst( Request ) );
        Range.Add( GetCount( Request ) );
        break;
    case 1:
        Range.Add( GetPlayers( Request )[0] );
        Range.Add( GetCount( Request ) );
        break;
    case 2:
    case 4: {
        char** Players = GetPlayers( Request );

        for ( i = 0; i < GetCount( Request ); i++ ) {
            Range.Add( Players[i] );
        }
        break;
    }
    case 3:
        Range.Add( GetFirst( Request ) );
        Range.Add( GetCount( Request ) );
        break;
    }
    Query.Add( Range );
    Message.Add( LastRequestId );
    Message.Add( Name );
    Message.Add( GetUnk2c( Request ) );
    Message.Add( GetUnk30( Request ) );
    Message.Add( Query );
    Message.Add( Filters );

    clDataList* Data = new clDataList;

    Data->Add( 1 );
    Data->Add( Message );
    if ( !IsState( StateReady ) ) {
        if ( IsState( StateStart ) ) {
            State = StateAsked;
            AskService();
        }
        if ( !Waiting.insert( _STL::pair<const unsigned int, clDataList*>( LastRequestId, Data ) )
                  .second ) {
            return 0;
        }
    } else {
        unsigned int Id = Proxy->Send( "ladderquery", MessageAnswer, Data );

        Sent.insert( _STL::pair<const unsigned int, unsigned int>( Id, LastRequestId ) );
        delete Data;
    }
    return LastRequestId;
}

// LadderClient::ReadAnswer: takes the next answer and keeps its entries under the number of the
// request, which it gives back with the result.
bool LadderClient::ReadAnswer( unsigned char* Result, int* Error, int* RequestId )
{
    clDataList Values;
    clDataList Answer;
    unsigned int Id = 0;

    TakeMessage( MessageAnswer );
    if ( Message == 0 ) {
        return false;
    }
    if ( !ReadResult( MessageAnswer, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( (int*)&Id, 2 ) ) {
        return false;
    }

    ExtAlloc::map<unsigned int, unsigned int, _STL::less<unsigned int> >::iterator Found =
        Sent.find( Id );

    if ( Sent.Tree.end() == Found ) {
        return false;
    }
    *RequestId = ( *Found ).second;
    Sent.erase( Found );
    if ( *Result == ResultOk ) {
        CLadderResults* Created = 0;
        int Status = CLadderResults::Create( Answer, &Created );

        if ( Status == CLadderResults::Done ) {
            _STL::pair<unsigned int, CLadderResults*> Entry =
                _STL::make_pair( (unsigned int)Created->GetId(), Created );

            Results.Tree.insert_unique(
                _STL::pair<const unsigned int, CLadderResults*>( Entry.first, Entry.second ) );
            *RequestId = Created->GetId();
        }
        switch ( Status ) {
        case CLadderResults::Done:
            break;
        case CLadderResults::BadMessage:
            *Result = ResultFailed;
            *Error = ErrorBadAnswer;
            break;
        case CLadderResults::Failed:
            *Result = ResultFailed;
            *Error = ErrorFailed;
            break;
        default:
            *Result = ResultFailed;
            *Error = 0;
            break;
        }
    }
    return true;
}

// LadderClient::NewRequest: starts a request for a ladder.
bool LadderClient::NewRequest( const char* Name, int In2c, int In30 )
{
    if ( Request == 0 ) {
        Request = new CLadderRequest( Name, In2c, In30 );
        return true;
    }
    Request->Clear();
    Request->SetLadder( Name, In2c, In30 );
    return true;
}

// LadderClient::AskPlayer: makes the request one for the entries around a player.
bool LadderClient::AskPlayer( const char* PlayerName, int Count )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->AskPlayer( PlayerName, Count );
}

// LadderClient::AskPlayers: makes the request one for the entries of some players.
bool LadderClient::AskPlayers( const char** PlayerNames, unsigned int Count, bool bExact )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->AskPlayers( PlayerNames, Count, bExact );
}

// LadderClient::AskRange: makes the request one for a range of entries.
bool LadderClient::AskRange( int First, int Count )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->AskRange( First, Count );
}

// LadderClient::SetGroup: limits the request to a group.
bool LadderClient::SetGroup( const char* Group, bool InC9 )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->SetGroup( Group, InC9 );
}

// LadderClient::SetFields: names the fields the answer must have.
bool LadderClient::SetFields( const char** FieldNames, unsigned int Count )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->SetFields( FieldNames, Count );
}

// LadderClient::Seek: goes to an entry of the answer to a request.
bool LadderClient::Seek( unsigned int RequestId, unsigned int Index )
{
    clPointerMap<unsigned int, CLadderResults*>::iterator Found = Results.find( RequestId );

    if ( Results.end() == Found ) {
        return false;
    }
    switch ( ( *Found ).second->Seek( Index ) ) {
    case CLadderResults::Done:
        return true;
    case CLadderResults::NoEntry:
        return false;
    }
    return true;
}

// LadderClient::Next: goes to the next entry of the answer to a request.
bool LadderClient::Next( unsigned int RequestId )
{
    clPointerMap<unsigned int, CLadderResults*>::iterator Found = Results.find( RequestId );

    if ( Results.end() == Found ) {
        return false;
    }
    if ( ( *Found ).second->IsAtEnd() ) {
        return false;
    }
    switch ( ( *Found ).second->Next() ) {
    case CLadderResults::Done:
        return true;
    case CLadderResults::NoEntry:
        return false;
    }
    return true;
}

// LadderClient::GetNumber: a number of the current entry of an answer, by its name.
bool LadderClient::GetNumber( unsigned int RequestId, const char* Name, int* Value )
{
    clPointerMap<unsigned int, CLadderResults*>::iterator Found = Results.find( RequestId );

    if ( Results.end() == Found ) {
        return false;
    }
    switch ( ( *Found ).second->GetNumber( clDataText( Name ), Value ) ) {
    case CLadderResults::NotANumber:
    case CLadderResults::NoEntry:
    case CLadderResults::NoSuchName:
        return false;
    }
    return true;
}

// LadderClient::GetText: a text of the current entry of an answer, by its name.
bool LadderClient::GetText( unsigned int RequestId, const char* Name, char* Value )
{
    clPointerMap<unsigned int, CLadderResults*>::iterator Found = Results.Tree.find( RequestId );

    if ( Results.end() == Found ) {
        return false;
    }

    clDataText Text;

    switch ( ( *Found ).second->GetText( clDataText( Name ), Text ) ) {
    case CLadderResults::Done:
        strncpy( Value, Text.c_str(), CLadderRequest::TextSize + 1 );
        Value[CLadderRequest::TextSize] = 0;
        break;
    case CLadderResults::NoEntry:
    case CLadderResults::NoSuchName:
        return false;
    }
    return true;
}

// LadderClient::SetCallbacks: replaces the callbacks; the default ones are deleted.
bool LadderClient::SetCallbacks( clLadderQueryCB* InCallbacks )
{
    if ( !bUserCallbacks ) {
        delete Callbacks;
    }
    bUserCallbacks = true;
    Callbacks = InCallbacks;
    return true;
}
