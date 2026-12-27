// gs_message_copy.cpp -- the copy constructor of a message to the ubi.com services
#include "cl_message.h"

// clGSMessage::clGSMessage: a copy, with its own copy of the data.
clGSMessage::clGSMessage( const clGSMessage& Other )
    : clMessage( Other )
    , Sender( Other.Sender )
    , Receiver( Other.Receiver )
{
    if ( Other.Data != 0 ) {
        Data = new clDataList( *Other.Data );
    } else {
        Data = new clDataList;
    }
}
