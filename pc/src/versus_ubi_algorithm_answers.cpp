// versus_ubi_algorithm_answers.cpp -- gives the answers of remote algorithms to their callers

#include "versus_ubi_call_stl.h"
#include "versus_ubi_algorithm_client.h"
#include "versus_ubi_ladder_client.h"

extern "C" void* __cdecl memset( void* Target, int Value, size_t Size );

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

    if ( Sent.end() == Found ) {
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
