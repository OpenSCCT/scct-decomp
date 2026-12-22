// versus_ubi_current_message_copy.cpp -- copies a message received by the ubi.com library

#include "versus_ubi_connection.h"

// CCurMessage::CCurMessage: copies another message with its data.
CCurMessage::CCurMessage( const CCurMessage& Other )
{
    Type = Other.Type;
    Data = new clDataList( *Other.Data );
    unk_0c = Other.unk_0c;
    unk_10 = Other.unk_10;
    unk_14 = Other.unk_14;
    ServerId = Other.ServerId;
}
