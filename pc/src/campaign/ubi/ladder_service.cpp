// ladder_service.cpp -- the requests to the ubi.com ladder service

#include "services.h"
#include "pointer_map_range.h"

template class clPointerMap<unsigned int, CLadderResults*>;
template class clPointerMap<unsigned int, clDataList*>;

// The values of a request.
inline int GetKind( const CLadderRequest* Request )
{
    return Request->Kind;
}

inline unsigned int GetFlags( const CLadderRequest* Request )
{
    return Request->Flags;
}

inline unsigned int GetCount( const CLadderRequest* Request )
{
    return Request->Count;
}

inline unsigned int GetFirst( const CLadderRequest* Request )
{
    return Request->First;
}

inline char** GetPlayers( const CLadderRequest* Request )
{
    return Request->Players;
}

inline char** GetTexts( const CLadderRequest* Request )
{
    return Request->Texts;
}

inline unsigned int GetTextCount( const CLadderRequest* Request )
{
    return Request->TextCount;
}

inline char** GetFields( const CLadderRequest* Request )
{
    return Request->Fields;
}

inline unsigned int GetFieldCount( const CLadderRequest* Request )
{
    return Request->FieldCount;
}

inline unsigned int GetUnk2c( const CLadderRequest* Request )
{
    return Request->unk_2c;
}

inline unsigned int GetUnk30( const CLadderRequest* Request )
{
    return Request->unk_30;
}

inline bool GetUnkC9( const CLadderRequest* Request )
{
    return Request->unk_c9;
}

// ServiceClient::AskLadderService: asks the router for the ladder service unless it is already connected.
bool ServiceClient::AskLadderService()
{
    if ( Proxy == 0 ) {
        return false;
    }

    bool bConnected = Proxy->IsConnected( "ladderquery", 0, 0 );

    if ( !bConnected ) {
        clDataList Data;
        clDataList Message;

        Data.Add( "ladderquery" );
        Data.Add( 0 );
        Data.Add( 0 );
        Message.Add( 1 );
        Message.Add( Data );
        Router->Send( MESSAGE_SERVICE, 1, &Message );
    }
    return true;
}

// ServiceClient::DisconnectLadders: leaves the ladder service.
bool ServiceClient::DisconnectLadders()
{
    if ( !IsProxyReady() ) {
        return false;
    }
    Proxy->CloseService( "ladderquery", 0, 0 );
    LadderState = StateStart;
    return true;
}

// ServiceClient::OnLadderService: the router has found the ladder service, or the waiting requests fail.
void ServiceClient::OnLadderService( unsigned char Result, int Error )
{
    if ( Result == MESSAGE_SUCCESS ) {
        LadderState = StateReady;
        return;
    }
    LadderState = StateStart;
    if ( Waiting.size() != 0 ) {
        clPointerMap<unsigned int, clDataList*>::iterator Current;

        for ( Current = Waiting.begin(); Current != Waiting.end(); ++Current ) {
            LadderCallbacks->OnAnswer( MESSAGE_FAILURE, ErrorDisconnected, ( *Current ).first );
        }
        Waiting.RemoveAll();
    }
}

// ServiceClient::OnLadderServiceLost: reports every waiting and every sent request as disconnected.
void ServiceClient::OnLadderServiceLost()
{
    LadderState = StateStart;
    if ( Waiting.size() != 0 ) {
        clPointerMap<unsigned int, clDataList*>::iterator Current;

        for ( Current = Waiting.begin(); Current != Waiting.end(); ++Current ) {
            LadderCallbacks->OnAnswer( MESSAGE_FAILURE, ErrorDisconnected, ( *Current ).first );
        }
        Waiting.RemoveAll();
    }
    if ( Sent.size() != 0 ) {
        ExtAlloc::map<unsigned int, unsigned int, _STL::less<unsigned int> >::iterator Current;

        for ( Current = Sent.begin(); Current != Sent.end(); ++Current ) {
            LadderCallbacks->OnAnswer( MESSAGE_FAILURE, ErrorDisconnected, ( *Current ).second );
        }
        Sent.clear();
    }
}

// ServiceClient::CloseLadders: forgets the request, what waits and the results, and leaves the
// service.
bool ServiceClient::CloseLadders()
{
    if ( Request != 0 ) {
        delete Request;
        Request = 0;
    }
    Waiting.RemoveAll();
    Results.RemoveAll();
    DisconnectLadders();
    return true;
}

// ServiceClient::SendLadderRequest: sends the request, or keeps it until the service is there; the number
// of the request, 0 when it cannot be kept.
int ServiceClient::SendLadderRequest()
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
    if ( GetFlags( Request ) & CLadderRequest::HasFields ) {
        char** FieldNames = GetFields( Request );

        for ( i = 0; i < GetFieldCount( Request ); i++ ) {
            Fields.Add( FieldNames[i] );
        }
    }
    if ( GetFlags( Request ) & CLadderRequest::HasGroup ) {
        Request->GetGroup( GroupName );
        Group.Add( GroupName );
        Group.Add( GetUnkC9( Request ) );
    }
    if ( GetFlags( Request ) & CLadderRequest::HasTexts ) {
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
    case CLadderRequest::AroundPlayer:
        Range.Add( GetPlayers( Request )[0] );
        Range.Add( GetCount( Request ) );
        break;
    case CLadderRequest::OfPlayers:
    case CLadderRequest::OfExactPlayers: {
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
    if ( !IsLadderState( StateReady ) ) {
        if ( IsLadderState( StateStart ) ) {
            LadderState = StateAsked;
            AskLadderService();
        }
        if ( !Waiting.insert( _STL::pair<const unsigned int, clDataList*>( LastRequestId,
                Data ) ) .second ) {
            return 0;
        }
    } else {
        unsigned int Id = Proxy->Send( "ladderquery", MessageLadderAnswer, Data );

        Sent.insert( _STL::pair<const unsigned int, unsigned int>( Id, LastRequestId ) );
        delete Data;
    }
    return LastRequestId;
}

// ServiceClient::HandleLadderAnswer: takes an answer and passes it to the callbacks.
bool ServiceClient::HandleLadderAnswer()
{
    int RequestId = 0;
    int Error = 0;
    unsigned char Result = MESSAGE_FAILURE;

    if ( ReadLadderAnswer( &Result, &Error, &RequestId ) ) {
        LadderCallbacks->OnAnswer( Result, Error, RequestId );
        return true;
    }
    return false;
}

// ServiceClient::ReadLadderAnswer: takes the next answer and keeps its entries under the number of the
// request, which it gives back with the result.
bool ServiceClient::ReadLadderAnswer( unsigned char* Result, int* Error, int* RequestId )
{
    clDataList Values;
    clDataList Answer;
    unsigned int Id = 0;

    TakeMessage( MessageLadderAnswer );
    if ( Message == 0 ) {
        return false;
    }
    if ( !ReadResult( MessageLadderAnswer, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( &Answer, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( &Id, 2 ) ) {
        return false;
    }

    ExtAlloc::map<unsigned int, unsigned int, _STL::less<unsigned int> >::iterator Found =
        Sent.find( Id );

    if ( Sent.end() == Found ) {
        return false;
    }
    *RequestId = ( *Found ).second;
    Sent.erase( Found );
    if ( *Result == MESSAGE_SUCCESS ) {
        CLadderResults* Created = 0;
        int Status = CLadderResults::Create( Answer, &Created );

        if ( Status == CLadderResults::Done ) {
            _STL::pair<unsigned int, CLadderResults*> Entry =
                _STL::make_pair( (unsigned int)Created->GetId(), Created );

            Results.insert(
                _STL::pair<const unsigned int, CLadderResults*>( Entry.first, Entry.second ) );
            *RequestId = Created->GetId();
        }
        switch ( Status ) {
        case CLadderResults::Done:
            break;
        case CLadderResults::BadMessage:
            *Result = MESSAGE_FAILURE;
            *Error = ErrorBadAnswer;
            break;
        case CLadderResults::Failed:
            *Result = MESSAGE_FAILURE;
            *Error = ErrorFailed;
            break;
        default:
            *Result = MESSAGE_FAILURE;
            *Error = 0;
            break;
        }
    }
    return true;
}

// ServiceClient::AskLadder: starts a request for a ladder.
bool ServiceClient::AskLadder( const char* Name, int In2c, int In30 )
{
    if ( Request == 0 ) {
        Request = new CLadderRequest( Name, In2c, In30 );
        return true;
    }
    Request->Clear();
    Request->SetLadder( Name, In2c, In30 );
    return true;
}

// ServiceClient::AskLadderPlayer: makes the request one for the entries around a player.
bool ServiceClient::AskLadderPlayer( const char* PlayerName, int Count )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->AskPlayer( PlayerName, Count );
}

// ServiceClient::AskLadderPlayers: makes the request one for the entries of some players.
bool ServiceClient::AskLadderPlayers( const char** PlayerNames, unsigned int Count, bool bExact )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->AskPlayers( PlayerNames, Count, bExact );
}

// ServiceClient::AskLadderRange: makes the request one for a range of entries.
bool ServiceClient::AskLadderRange( int First, int Count )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->AskRange( First, Count );
}

// ServiceClient::SetLadderGroup: limits the request to a group.
bool ServiceClient::SetLadderGroup( const char* Group, bool InC9 )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->SetGroup( Group, InC9 );
}

// ServiceClient::SetLadderFields: names the fields the answer must have.
bool ServiceClient::SetLadderFields( const char** FieldNames, unsigned int Count )
{
    if ( Request == 0 ) {
        return false;
    }
    return Request->SetFields( FieldNames, Count );
}

// ServiceClient::GetLadderSize: how many entries the answer to a request holds.
bool ServiceClient::GetLadderSize( unsigned int RequestId, int* Size )
{
    clPointerMap<unsigned int, CLadderResults*>::iterator Found = Results.find( RequestId );

    if ( Results.end() == Found ) {
        return false;
    }
    *Size = ( *Found ).second->GetId();
    return true;
}

// ServiceClient::GetResultCount: how many entries of the ladder came with the answer.
bool ServiceClient::GetResultCount( unsigned int RequestId, int* Count )
{
    clPointerMap<unsigned int, CLadderResults*>::iterator Found = Results.find( RequestId );

    if ( Results.end() == Found ) {
        return false;
    }
    *Count = ( *Found ).second->Count();
    return true;
}

// ServiceClient::SeekResult: goes to an entry of the answer to a request.
bool ServiceClient::SeekResult( unsigned int RequestId, unsigned int Index )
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

// ServiceClient::NextResult: goes to the next entry of the answer to a request.
bool ServiceClient::NextResult( unsigned int RequestId )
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

// ServiceClient::GetResultNumber: a number of the current entry of an answer, by its name.
bool ServiceClient::GetResultNumber( unsigned int RequestId, const char* Name, int* Value )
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

// ServiceClient::GetResultText: a text of the current entry of an answer, by its name.
bool ServiceClient::GetResultText( unsigned int RequestId, const char* Name, char* Value )
{
    clPointerMap<unsigned int, CLadderResults*>::iterator Found = Results.find( RequestId );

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

// ServiceClient::SetLadderCallbacks: replaces the callbacks; the default ones are deleted.
bool ServiceClient::SetLadderCallbacks( clLadderQueryCB* InCallbacks )
{
    if ( !bUserLadderCallbacks ) {
        delete LadderCallbacks;
    }
    bUserLadderCallbacks = true;
    LadderCallbacks = InCallbacks;
    return true;
}

// ServiceClient::TickLadders: sends up to 24 of the requests that wait, or leaves the service two minutes
// after the last one; then handles the service's messages.
bool ServiceClient::TickLadders( int Milliseconds )
{
    if ( LadderState == StateReady ) {
        if ( Waiting.size() != 0 ) {
            clPointerMap<unsigned int, clDataList*>::iterator Current = Waiting.begin();
            int Count = 25;

            while ( Current != Waiting.end() && --Count != 0 ) {
                unsigned int Id = Proxy->Send( "ladderquery", 0, 0, MessageLadderAnswer,
                    ( *Current ).second );
                _STL::pair<unsigned int, unsigned int> Entry =
                    _STL::make_pair( Id, ( *Current ).first );

                Sent.insert(
                    _STL::pair<const unsigned int, unsigned int>( Entry.first, Entry.second ) );
                Waiting.Erase( Current++ );
            }
        } else {
            long Now = time( 0 );

            if ( difftime( Now, LastSendTime ) > 120.0 ) {
                DisconnectLadders();
            }
        }
    }
    if ( Proxy != 0 ) {
        Proxy->Receive( "ladderquery", Milliseconds );
    }
    return true;
}

// ServiceClient::DropResults
void ServiceClient::DropResults( unsigned int RequestId )
{
    Results.Erase( RequestId );
}
