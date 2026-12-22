// versus_ubi_ladder_client_tick.cpp -- the regular work of the client of the ubi.com ladder service

#include "versus_ubi_ladder_client.h"

extern "C" long __cdecl time( long* Out );
extern "C" double __cdecl difftime( long End, long Start );

namespace _STL {
    template <class T1, class T2>
    inline pair<T1, T2> make_pair( const T1& First, const T2& Second )
    {
        return pair<T1, T2>( First, Second );
    }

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

// LadderClient::Tick: sends up to 24 of the requests that wait, or connects again two minutes
// after the last one; then handles the service's messages.
bool LadderClient::Tick( int Argument )
{
    if ( State == StateReady ) {
        if ( Waiting.size() != 0 ) {
            clPointerMap<unsigned int, clDataList*>::iterator Current = Waiting.begin();
            int Count = 25;

            while ( Current != Waiting.end() && --Count != 0 ) {
                unsigned int Id = Proxy->Send( "ladderquery", 0, 0, MessageAnswer,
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
                Connect();
            }
        }
    }
    if ( Proxy != 0 ) {
        Proxy->Receive( "ladderquery", Argument );
    }
    return true;
}
