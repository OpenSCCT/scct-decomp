// versus_cl_gs_message_encode_unwind.cpp -- clGSMessage::Encode with the header filled in one place
//
// Encode is recorded from versus_cl_gs_message_encode.cpp, which writes the six calls that fill the
// header twice. Its exception states show that both branches used one inline function: only then
// does the compiler keep the six states of the binary. This source gives the same Encode and the
// unwind section too, so it can take the place of the older one.

#include "versus_cl_message.h"

// SetHeader: fills the header of a message to the services. The name is invented.
inline void SetHeader( UbiMessageHeader* Header, unsigned Size, const clGSMessage* Message )
{
    UbiMessageHeader::SetSize( Header, Size );
    UbiMessageHeader::SetKind( Header, Message->MessageKind );
    UbiMessageHeader::SetPriority( Header, Message->Priority );
    UbiMessageHeader::SetType( Header, Message->Type );
    UbiMessageHeader::SetSender( Header, Message->Sender );
    UbiMessageHeader::SetReceiver( Header, Message->Receiver );
}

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
        SetHeader( Header, UBI_SERVICE_HEADER_SIZE, this );
        *Size = UBI_SERVICE_HEADER_SIZE;
        return (unsigned char*)Header;
    }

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
    SetHeader( Header, *Size, this );

    unsigned char* Output = (unsigned char*)UbiAllocate( *Size );

    memcpy( Output, Header, UBI_SERVICE_HEADER_SIZE );
    memcpy( Output + UBI_SERVICE_HEADER_SIZE, Enciphered, EncipheredSize );
    UbiRelease( Header );
    UbiRelease( Enciphered );
    UbiRelease( Plain );
    return Output;
}
