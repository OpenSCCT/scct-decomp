// versus_cl_gs_message.cpp -- how a message to the ubi.com services becomes bytes
#include "versus_cl_message.h"

// clGSMessage::Encode: writes the message's list of data as bytes, enciphers them and puts the
// header in front. A message without data is its header alone.
unsigned char* clGSMessage::Encode( unsigned* Size )
{
    clDataBin Body;
    clDataSerialize Serializer;

    Serializer.Save( Data, &Body );

    unsigned BodySize = Body.size();
    UbiMessageHeader* Header = (UbiMessageHeader*)UbiAllocate( UBI_SERVICE_HEADER_SIZE );

    memset( Header, 0, UBI_SERVICE_HEADER_SIZE );
    if ( BodySize == 0 ) {
        UbiMessageHeader::SetSize( Header, UBI_SERVICE_HEADER_SIZE );
        UbiMessageHeader::SetKind( Header, MessageKind );
        UbiMessageHeader::SetPriority( Header, Priority );
        UbiMessageHeader::SetType( Header, Type );
        UbiMessageHeader::SetSender( Header, Sender );
        UbiMessageHeader::SetReceiver( Header, Receiver );
        *Size = UBI_SERVICE_HEADER_SIZE;
        return (unsigned char*)Header;
    } else {
        unsigned char* Plain = (unsigned char*)UbiAllocate( BodySize );
        const char* From = Body.begin();
        unsigned char* To = Plain;
        unsigned EncipheredSize;

        for ( int Count = Body.end() - From; Count > 0; --Count ) {
            *To = *From;
            ++From;
            ++To;
        }
        Encipher( Plain, BodySize, 0, &EncipheredSize );

        unsigned char* Enciphered = (unsigned char*)UbiAllocate( EncipheredSize );

        Encipher( Plain, BodySize, Enciphered, &EncipheredSize );
        *Size = EncipheredSize + UBI_SERVICE_HEADER_SIZE;
        UbiMessageHeader::SetSize( Header, *Size );
        UbiMessageHeader::SetKind( Header, MessageKind );
        UbiMessageHeader::SetPriority( Header, Priority );
        UbiMessageHeader::SetType( Header, Type );
        UbiMessageHeader::SetSender( Header, Sender );
        UbiMessageHeader::SetReceiver( Header, Receiver );

        unsigned char* Output = (unsigned char*)UbiAllocate( *Size );

        memcpy( Output, Header, UBI_SERVICE_HEADER_SIZE );
        memcpy( Output + UBI_SERVICE_HEADER_SIZE, Enciphered, EncipheredSize );
        UbiRelease( Header );
        UbiRelease( Enciphered );
        UbiRelease( Plain );
        return Output;
    }
}
