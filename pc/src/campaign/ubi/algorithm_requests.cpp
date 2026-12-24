// algorithm_requests.cpp -- the client that has the ubi.com service run algorithms

#include "call_stl.h"
#include "services.h"
#include <string.h>

// ServiceClient::OpenAlgorithms: takes the name of the set of algorithms to call.
int ServiceClient::OpenAlgorithms( const char* InName )
{
    if ( AlgorithmState != StateClosed ) {
        return AlgorithmErrorOpen;
    }
    AlgorithmState = StateStart;
    strncpy( AlgorithmName, InName, AlgorithmNameSize );
    AlgorithmName[AlgorithmNameSize] = 0;
    return AlgorithmOk;
}

// ServiceClient::CloseAlgorithms: fails the calls that are left and forgets the name.
int ServiceClient::CloseAlgorithms()
{
    if ( AlgorithmState != StateStart && AlgorithmState != StateClosed ) {
        DisconnectAlgorithms();
        OnAlgorithmServiceLost();
    }
    AlgorithmState = StateClosed;
    memset( AlgorithmName, 0, sizeof( AlgorithmName ) );
    return AlgorithmOk;
}

// ServiceClient::TickAlgorithms: sends the calls that wait, handles the service's messages, and
// leaves the service two minutes after the last call.
int ServiceClient::TickAlgorithms( int Milliseconds )
{
    if ( AlgorithmState == StateClosed ) {
        return AlgorithmErrorClosed;
    }
    if ( AlgorithmState != StateStart ) {
        if ( AlgorithmState == StateReady ) {
            ExtAlloc::list<AlgorithmCall>::iterator Waiting = AlgorithmQueue.begin();

            while ( Waiting != AlgorithmQueue.end() ) {
                SendAlgorithmCall( *Waiting );
                Waiting = AlgorithmQueue.erase( Waiting );
            }
        }
        Proxy->Receive( "remotealgorithm", 0, 0, Milliseconds );

        long Now = time( 0 );

        if ( difftime( Now, LastCallTime ) > 120.0 ) {
            DisconnectAlgorithms();
        }
    }
    return AlgorithmOk;
}

// ServiceClient::CallAlgorithm: calls a function of the set; the call waits until the service is
// ready.
int ServiceClient::CallAlgorithm( unsigned int Function, const AlgorithmValue* Values, int Count,
    AlgorithmCallback Callback, void* UserData, unsigned int* CallId )
{
    if ( AlgorithmState == StateClosed ) {
        return AlgorithmErrorClosed;
    }
    LastCallTime = time( 0 );

    clDataList Arguments;

    for ( int i = 0; i != Count; i++ ) {
        if ( Values[i].Type == AlgorithmValue::Number ) {
            Arguments.Add( Values[i].Value );
        }
    }

    clDataList Request;

    Request.Add( AlgorithmName );
    Request.Add( Function );
    Request.Add( Arguments );

    SharedPointer<clDataList> Message( new clDataList );

    Message->Add( 1 );
    Message->Add( Request );
    *CallId = NextAlgorithmId;
    NextAlgorithmId++;

    AlgorithmCall NewCall( *CallId, Message, Callback, UserData );

    if ( AlgorithmState != StateReady ) {
        if ( AlgorithmState == StateStart ) {
            AskAlgorithmService();
        }
        AlgorithmQueue.push_back( NewCall );
    } else {
        SendAlgorithmCall( NewCall );
    }
    return AlgorithmOk;
}

// ServiceClient::AskAlgorithmService: asks the router for the service.
void ServiceClient::AskAlgorithmService()
{
    clDataList Message;
    clDataList Data;

    Data.Add( "remotealgorithm" );
    Data.Add( 0 );
    Data.Add( 0 );
    Message.Add( 1 );
    Message.Add( Data );
    AlgorithmState = StateAsked;
    Router->Send( MESSAGE_SERVICE, 1, &Message );
}

// ServiceClient::DisconnectAlgorithms: leaves the service.
void ServiceClient::DisconnectAlgorithms()
{
    if ( IsProxyReady() ) {
        Proxy->CloseService( "remotealgorithm", 0, 0 );
    }
}

// ServiceClient::SendAlgorithmCall: sends a call and keeps it under the number the proxy gave it.
void ServiceClient::SendAlgorithmCall( const AlgorithmCall& NewCall )
{
    unsigned int Id = Proxy->Send( "remotealgorithm", 0, 0, MessageAlgorithmCall,
        NewCall.Message.Get() );

    if ( Id != 0 ) {
        Algorithms.insert( _STL::make_pair( Id, NewCall ) );
    }
}

// ServiceClient::ReadAlgorithmAnswer: takes the next message of a type: the number of its call, its
// result and its data.
bool ServiceClient::ReadAlgorithmAnswer( unsigned short MessageType, unsigned int* AnsweredId,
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
    if ( !Values.GetNumber( AnsweredId, 2 ) ) {
        return false;
    }
    return true;
}

// ServiceClient::OnAlgorithmService: the answer to AskAlgorithmService.
void ServiceClient::OnAlgorithmService( unsigned char Result, int Error )
{
    if ( Result == MESSAGE_SUCCESS ) {
        AlgorithmState = StateReady;
    } else {
        OnAlgorithmServiceLost();
    }
}

// ServiceClient::OnAlgorithmServiceLost: tells every call that is left that the service is gone.
void ServiceClient::OnAlgorithmServiceLost()
{
    AlgorithmState = StateStart;
    LastCallTime = 0;

    ExtAlloc::list<AlgorithmCall>::iterator Waiting;

    for ( Waiting = AlgorithmQueue.begin(); Waiting != AlgorithmQueue.end(); ++Waiting ) {
        if ( ( *Waiting ).Callback != 0 ) {
            ( *Waiting ).Callback( ( *Waiting ).UserData, ( *Waiting ).Id,
                AlgorithmErrorDisconnected, 0, 0 );
        }
    }
    AlgorithmQueue.clear();

    AlgorithmCalls::iterator Current;

    for ( Current = Algorithms.begin(); Current != Algorithms.end(); ++Current ) {
        if ( ( *Current ).second.Callback != 0 ) {
            ( *Current ).second.Callback( ( *Current ).second.UserData, ( *Current ).second.Id,
                AlgorithmErrorDisconnected, 0, 0 );
        }
    }
    Algorithms.clear();
}
