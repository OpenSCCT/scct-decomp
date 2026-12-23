// versus_ubi_algorithm_answers.cpp -- gives the answers of remote algorithms to their callers

#include "versus_ubi_call_stl.h"
#include "versus_ubi_algorithm_client.h"
#include "versus_ubi_ladder_client.h"

extern "C" void* __cdecl memset( void* Target, int Value, size_t Size );

// LadderClient::AskService: recorded from versus_ubi_ladder_client.cpp. guess: the original had the
// ladder and the algorithm functions in one file; the compiler numbers the exception states of
// AlgorithmClient::HandleAnswer as retail does only when this function comes before it.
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

// AlgorithmClient::HandleAnswer: gives the next answer to the call it belongs to.
// FAKEMATCH: the original compares with Sent.end(), without the cast. With it the compiler counts
// one step less and then calls the destructor of the shared pointer as the program does.
bool AlgorithmClient::HandleAnswer()
{
    unsigned int Id = 0;
    unsigned char Result = 0;
    int Error = 0;
    clDataList Data;

    if ( !ReadAnswer( MessageCall, &Id, &Result, &Error, &Data ) ) {
        return false;
    }

    AlgorithmCalls::iterator Found = Sent.find( Id );

    if ( ( (const AlgorithmCalls&)Sent ).end() == Found ) {
        return false;
    }

    AlgorithmCall Answered = ( *Found ).second;

    Sent.erase( Found );
    if ( Result == ResultFailed ) {
        if ( Answered.Callback != 0 ) {
            Answered.Callback( Answered.UserData, Answered.Id, Error | 0x82230000, 0, 0 );
        }
        return true;
    }

    unsigned short Status = 0;
    clDataList Outer;
    clDataList Numbers;

    if ( !Data.GetNumber( &Status, 0 ) || !Data.GetList( &Outer, 1 )
        || !Outer.GetList( &Numbers, 0 ) || Status != 1 ) {
        if ( Answered.Callback != 0 ) {
            Answered.Callback( Answered.UserData, Answered.Id, ErrorBadAnswer, 0, 0 );
        }
        return true;
    }

    AlgorithmValue* Values = 0;
    unsigned int Count = Numbers.Count();

    if ( Count != 0 ) {
        Values = (AlgorithmValue*)UbiAllocate( Count * sizeof( AlgorithmValue ) );
        for ( unsigned int i = 0; i != Count; i++ ) {
            int Value = 0;

            Numbers.GetNumber( &Value, i );
            Values[i].Type = AlgorithmValue::Number;
            Values[i].Value = Value;
        }
    }
    if ( Answered.Callback != 0 ) {
        Answered.Callback( Answered.UserData, Answered.Id, Ok, Values, Count );
    }
    UbiRelease( Values );
    return true;
}
