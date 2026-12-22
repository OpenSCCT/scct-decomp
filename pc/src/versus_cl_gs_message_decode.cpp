// versus_cl_gs_message_decode.cpp -- how a message from the ubi.com services is read
#include "versus_cl_message.h"

// clGSMessage::Decode: reads the message from its bytes. False when they are not one message or
// hold no list of data.
bool clGSMessage::Decode( const unsigned char* Bytes, unsigned Size )
{
    clDataBin Body;
    clDataSerialize Serializer;
    clDataList Unused;

    Data = new clDataList;
    if ( Size < UBI_SERVICE_HEADER_SIZE ) {
        return false;
    }
    if ( UbiMessageHeader::GetSize( (UbiMessageHeader*)Bytes ) != Size ) {
        return false;
    }
    Priority = UbiMessageHeader::GetPriority( (UbiMessageHeader*)Bytes );
    Type = UbiMessageHeader::GetType( (UbiMessageHeader*)Bytes );
    Sender = UbiMessageHeader::GetSender( (UbiMessageHeader*)Bytes );
    Receiver = UbiMessageHeader::GetReceiver( (UbiMessageHeader*)Bytes );

    unsigned BodySize = Size - UBI_SERVICE_HEADER_SIZE;

    if ( BodySize == 0 ) {
        return true;
    }

    const unsigned char* Start = Bytes + UBI_SERVICE_HEADER_SIZE;
    unsigned PlainSize;

    Decipher( Start, BodySize, 0, &PlainSize );

    unsigned char* Plain = (unsigned char*)UbiAllocate( PlainSize );

    memset( Plain, 0, PlainSize );
    Decipher( Start, BodySize, Plain, &PlainSize );
    Body.Set( (char*)Plain, PlainSize );
    if ( !Serializer.Load( &Body, Data ) ) {
        UbiRelease( Plain );
        return false;
    }
    UbiRelease( Plain );
    return true;
}
