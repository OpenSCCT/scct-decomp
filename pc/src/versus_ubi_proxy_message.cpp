// versus_ubi_proxy_message.cpp -- ends a message that waited for the proxy

#include "versus_ubi_proxy_connection.h"

typedef _STL::_STLP_alloc_proxy<_STL::_List_node<clData*>*, _STL::_List_node<clData*>,
    ExtAlloc::Allocator<_STL::_List_node<clData*> > > ListHeader;

// FAKEMATCH: the original is clProxyConnection, 0x26c380 to 0x26d1b4, whose lists of data make
// the compiler emit the empty destructor of a list's header before clProxyMessage's. Here a
// function that only holds such a header does it.
void HoldListHeader( const ExtAlloc::Allocator<_STL::_List_node<clData*> >& Allocator )
{
    ListHeader Header( Allocator, 0 );

    UbiDebugPrint( GUbiEmptyText );
}

// DeleteFirstMessage: names the list, whose functions end the messages.
void DeleteFirstMessage( clPointerList<clProxyMessage*>* Messages )
{
    Messages->clPointerList<clProxyMessage*>::RemoveFirst();
}
