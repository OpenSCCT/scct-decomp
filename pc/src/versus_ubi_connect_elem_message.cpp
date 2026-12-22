// versus_ubi_connect_elem_message.cpp -- the next message of a connection, whatever way it came

#include "versus_ubi_connect_elem.h"

// FAKEMATCH: the original is a member of clConnectElem itself, which its header does not declare:
// the next message, and where it came from.
class clConnectElemWithSource : public clConnectElem {
public:
    clMessage* TakeMessage( unsigned char* Source );
};

// clConnectElem::GetMessage
clMessage* clConnectElem::GetMessage()
{
    unsigned char Source;

    return static_cast<clConnectElemWithSource*>( this )->TakeMessage( &Source );
}
