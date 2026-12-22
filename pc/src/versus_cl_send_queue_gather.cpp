// versus_cl_send_queue_gather.cpp -- how the ubi.com library packs waiting messages for one send

#include "versus_cl_message_queue.h"

// clSendMsgQueue::Gather: copies as many of the first messages as fit into one block, or the
// first alone when it is larger than that.
unsigned char* clSendMsgQueue::Gather( int MaxSize, int* GatheredSize )
{
    unsigned char* Block = 0;
    int Gathered = 0;
    short Messages = 0;
    bool bFull = false;
    iterator Position;

    for ( Position = begin(); Position != end() && !bFull; ++Position ) {
        int Size = ( *Position )->Size;

        if ( Gathered + Size >= MaxSize ) {
            if ( Gathered == 0 ) {
                Gathered = Size;
                Messages++;
            }
            bFull = true;
        } else {
            Gathered += Size;
            Messages++;
        }
    }
    if ( Gathered != 0 ) {
        Block = (unsigned char*)UbiAllocate( Gathered );
        int Offset = 0;
        short i = 0;

        for ( Position = begin(); Position != end() && i < Messages; ++Position, ++i ) {
            memcpy( Block + Offset, ( *Position )->Bytes, ( *Position )->Size );
            Offset += ( *Position )->Size;
        }
        *GatheredSize = Gathered;
    } else {
        *GatheredSize = 0;
    }
    return Block;
}
