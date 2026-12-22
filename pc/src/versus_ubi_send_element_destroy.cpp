// versus_ubi_send_element_destroy.cpp -- a waiting message gives back its bytes

#include "versus_cl_message_queue.h"

// clSendElement::~clSendElement
clSendElement::~clSendElement()
{
    if ( Bytes != 0 ) {
        UbiRelease( Bytes );
    }
}
