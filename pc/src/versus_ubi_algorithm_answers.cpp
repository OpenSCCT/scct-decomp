// versus_ubi_algorithm_answers.cpp -- gives the answers of remote algorithms to their callers

#include "versus_ubi_call_stl.h"
#include "versus_ubi_services.h"

// ServiceClient::AskLadderService: recorded from versus_ubi_ladder_client.cpp. guess: the original had the
// ladder and the algorithm functions in one file; the compiler numbers the exception states of
// ServiceClient::HandleAlgorithmAnswer as retail does only when this function comes before it.
bool ServiceClient::AskLadderService()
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
        Router->Send( 0xcc, 1, &Message );
    }
    return true;
}

// ServiceClient::HandleAlgorithmAnswer: gives the next answer to the call it belongs to.
// FAKEMATCH: the original compares with Algorithms.end(), without the cast. With it the compiler counts
// one step less and then calls the destructor of the shared pointer as the program does.
bool ServiceClient::HandleAlgorithmAnswer()
{
    unsigned int Id = 0;
    unsigned char Result = 0;
    int Error = 0;
    clDataList Data;

    if ( !ReadAlgorithmAnswer( MessageAlgorithmCall, &Id, &Result, &Error, &Data ) ) {
        return false;
    }

    AlgorithmCalls::iterator Found = Algorithms.find( Id );

    if ( ( (const AlgorithmCalls&)Algorithms ).end() == Found ) {
        return false;
    }

    AlgorithmCall Answered = ( *Found ).second;

    Algorithms.erase( Found );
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
            Answered.Callback( Answered.UserData, Answered.Id, AlgorithmErrorBadAnswer, 0, 0 );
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
        Answered.Callback( Answered.UserData, Answered.Id, AlgorithmOk, Values, Count );
    }
    UbiRelease( Values );
    return true;
}
