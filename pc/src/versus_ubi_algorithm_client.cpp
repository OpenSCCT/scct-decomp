// versus_ubi_algorithm_client.cpp -- the client that has the ubi.com service run algorithms

#include "versus_ubi_call_stl.h"
#include "versus_ubi_algorithm_client.h"
#include <string.h>

extern "C" long __cdecl time( long* Out );
extern "C" double __cdecl difftime( long End, long Start );
extern "C" char* __cdecl strncpy( char* Target, const char* Source, size_t Size );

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

// AlgorithmClient::Open: takes the name of the set of algorithms to call.
int AlgorithmClient::Open( const char* InName )
{
    if ( State != StateClosed ) {
        return ErrorOpen;
    }
    State = StateStart;
    strncpy( Name, InName, NameSize );
    Name[NameSize] = 0;
    return Ok;
}

// AlgorithmClient::Close: fails the calls that are left and forgets the name.
int AlgorithmClient::Close()
{
    if ( State != StateStart && State != StateClosed ) {
        Connect();
        FailCalls();
    }
    State = StateClosed;
    memset( Name, 0, sizeof( Name ) );
    return Ok;
}

// AlgorithmClient::Tick: sends the calls that wait, handles the service's messages, and
// connects again two minutes after the last call.
int AlgorithmClient::Tick( int Argument )
{
    if ( State == StateClosed ) {
        return ErrorClosed;
    }
    if ( State != StateStart ) {
        if ( State == StateReady ) {
            ExtAlloc::list<AlgorithmCall>::iterator Waiting = Queue.begin();

            while ( Waiting != Queue.end() ) {
                SendCall( *Waiting );
                Waiting = Queue.erase( Waiting );
            }
        }
        Proxy->Receive( "remotealgorithm", 0, 0, Argument );

        long Now = time( 0 );

        if ( difftime( Now, LastCallTime ) > 120.0 ) {
            Connect();
        }
    }
    return Ok;
}

// AlgorithmClient::StartCall: calls a function of the set; the call waits until the service is
// ready.
int AlgorithmClient::StartCall( int Function, const AlgorithmValue* Values, int Count,
    AlgorithmCallback Callback, void* UserData, unsigned int* CallId )
{
    if ( State == StateClosed ) {
        return ErrorClosed;
    }
    LastCallTime = time( 0 );

    clDataList Arguments;

    for ( int i = 0; i != Count; i++ ) {
        if ( Values[i].Type == AlgorithmValue::Number ) {
            Arguments.Add( Values[i].Value );
        }
    }

    clDataList Request;

    Request.Add( Name );
    Request.Add( Function );
    Request.Add( Arguments );

    SharedPointer<clDataList> Message( new clDataList );

    Message->Add( 1 );
    Message->Add( Request );
    *CallId = NextId;
    NextId++;

    AlgorithmCall NewCall( *CallId, Message, Callback, UserData );

    if ( State != StateReady ) {
        if ( State == StateStart ) {
            AskService();
        }
        Queue.push_back( NewCall );
    } else {
        SendCall( NewCall );
    }
    return Ok;
}

// AlgorithmClient::AskService: asks the router for the service.
void AlgorithmClient::AskService()
{
    clDataList Message;
    clDataList Data;

    Data.Add( "remotealgorithm" );
    Data.Add( 0 );
    Data.Add( 0 );
    Message.Add( 1 );
    Message.Add( Data );
    State = StateAsked;
    Router->Send( 0xcc, 1, Message );
}

// AlgorithmClient::Connect: connects the proxy to the service.
void AlgorithmClient::Connect()
{
    if ( IsProxyReady() ) {
        Proxy->Connect( "remotealgorithm", 0, 0 );
    }
}

// AlgorithmClient::SendCall: sends a call and keeps it under the number the proxy gave it.
void AlgorithmClient::SendCall( const AlgorithmCall& NewCall )
{
    unsigned int Id = Proxy->Send( "remotealgorithm", 0, 0, MessageCall, NewCall.Message.Get() );

    if ( Id != 0 ) {
        Sent.insert( _STL::make_pair( Id, NewCall ) );
    }
}

// AlgorithmClient::ReadAnswer: takes the next message of a type: the number of its call, its
// result and its data.
bool AlgorithmClient::ReadAnswer( unsigned short MessageType, unsigned int* AnsweredId,
    unsigned char* Result, int* Error, clDataList* Data )
{
    clDataList Values;

    TakeMessage( MessageType );
    if ( Message == 0 ) {
        return false;
    }
    if ( !ReadResult( MessageType, Result, Error ) ) {
        return false;
    }
    if ( !Message->Data->GetList( &Values, 1 ) ) {
        return false;
    }
    if ( !Values.GetList( Data, 1 ) ) {
        return false;
    }
    if ( !Values.GetNumber( (int*)AnsweredId, 2 ) ) {
        return false;
    }
    return true;
}

// AlgorithmClient::FailCalls: tells every call that is left that the service is gone.
void AlgorithmClient::FailCalls()
{
    State = StateStart;
    LastCallTime = 0;

    ExtAlloc::list<AlgorithmCall>::iterator Waiting;

    for ( Waiting = Queue.begin(); Waiting != Queue.end(); ++Waiting ) {
        if ( ( *Waiting ).Callback != 0 ) {
            ( *Waiting ).Callback( ( *Waiting ).UserData, ( *Waiting ).Id,
                ErrorDisconnected, 0, 0 );
        }
    }
    Queue.clear();

    AlgorithmCalls::iterator Current;

    for ( Current = Sent.begin(); Current != Sent.end(); ++Current ) {
        if ( ( *Current ).second.Callback != 0 ) {
            ( *Current ).second.Callback( ( *Current ).second.UserData, ( *Current ).second.Id,
                ErrorDisconnected, 0, 0 );
        }
    }
    Sent.clear();
}
