// connect_elem_message.cpp -- the next message of a connection, whatever way it came

#include "connect_elem.h"

// clConnectElem::GetMessage
clMessage* clConnectElem::GetMessage()
{
    unsigned char Source;

    return TakeMessage( &Source );
}
