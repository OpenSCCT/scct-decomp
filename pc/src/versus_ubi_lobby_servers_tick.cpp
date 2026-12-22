// versus_ubi_lobby_servers_tick.cpp -- the periodic work on the ubi.com library's lobby servers

#include "versus_ubi_lobby_servers.h"

extern "C" long __cdecl time( long* Out );
extern "C" double __cdecl difftime( long End, long Start );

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

// CLobbySrvConnectionList::Tick: removes the servers whose connections were lost, and closes the
// connection of a closing server that has had no rooms for 30 seconds. It returns false once
// there have been no servers and no received messages for more than 5 seconds. A server's unk_84
// is its state, and unk_90 the time since which it has had no rooms.
bool CLobbySrvConnectionList::Tick()
{
    int Lost;

    while ( ( Lost = Update() ) != 0 ) {
        if ( !RemoveServer( Lost ) ) {
            break;
        }
    }

    long Now = time( 0 );

    if ( Addresses.size() == 0 && Received.size() == 0 ) {
        if ( EmptyTime == 0 ) {
            EmptyTime = time( 0 );
        }
        if ( difftime( Now, EmptyTime ) > 5.0 ) {
            return false;
        }
        return true;
    }
    EmptyTime = 0;

    UbiAddressMap::iterator It = Addresses.begin();

    while ( It != Addresses.end() ) {
        if ( ( *It ).second.unk_84 == ServerClosing && ( *It ).second.Users.size() == 0 ) {
            if ( ( *It ).second.unk_90 == 0 ) {
                ( *It ).second.unk_90 = Now;
            } else if ( difftime( Now, ( *It ).second.unk_90 ) > 30.0 ) {
                Disconnect( ( *It ).first );
            }
        }
        ++It;
    }
    return true;
}
