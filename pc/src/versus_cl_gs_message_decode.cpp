// versus_cl_gs_message_decode.cpp -- how a message from the ubi.com services is read
#include "versus_cl_message.h"

extern "C" int __cdecl printf( const char* Format, ... );

enum {
    UBI_MESSAGE_ACCEPTED = 0x26,            // guess: both answer another message, whose type is
    UBI_MESSAGE_REFUSED = 0x27,             // the first of their data
    UBI_MESSAGE_LOBBY = 0xd1                // guess: wraps the messages of the lobby
};

// clGSMessage::Decode: reads the message from its bytes. False when they are not one message or
// hold no list of data.
bool clGSMessage::Decode( const unsigned char* Bytes, unsigned Size )
{
    clDataBin Body;
    clDataSerialize Serializer;
    clDataList Unused;   // NOTE: original constructs this and never uses it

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

// clGSMessage::Print: writes the type of the message and its data to the console.
void clGSMessage::Print()
{
    char Name[0x80];
    unsigned short DataType;
    unsigned short AnsweredType;            // guess: only its first byte is set for a message

    GetTypeName( Type, Name );
    printf( "[%s] ", Name );
    if ( Type == UBI_MESSAGE_ACCEPTED || Type == UBI_MESSAGE_REFUSED ) {
        clDataList Answer;

        if ( !Data->GetBytes( &AnsweredType, 1, 0 ) ) {
            Data->GetNumber( &DataType, 0 );
            *(unsigned char*)&AnsweredType = (unsigned char)DataType;
        }
        GetTypeName( AnsweredType, Name );
        printf( "[%s", Name );
        if ( Data->GetList( &Answer, 1 ) ) {
            Answer.Print();
        }
        printf( "]\n" );
        return;
    }
    if ( Type == UBI_MESSAGE_LOBBY ) {
        bool bFromPlayer = false;
        clDataList Values;

        Data->GetNumber( &DataType, 0 );
        if ( DataType == 0 ) {
            char Player[0x10];
            clDataList Wrapped;

            Data->GetText( Player, 0, sizeof( Player ) );
            Data->GetList( &Wrapped, 1 );
            Wrapped.GetNumber( &DataType, 0 );
            Wrapped.GetList( &Values, 1 );
            printf( "[\"%s\" ", Player );
            bFromPlayer = true;
        } else {
            Data->GetList( &Values, 1 );
        }
        GetServiceTypeName( DataType, Name );
        printf( "[%s", Name );
        if ( DataType == UBI_MESSAGE_ACCEPTED || DataType == UBI_MESSAGE_REFUSED ) {
            clDataList Answer;

            Values.GetNumber( &AnsweredType, 0 );
            GetServiceTypeName( AnsweredType, Name );
            printf( "[%s", Name );
            if ( Values.GetList( &Answer, 1 ) ) {
                Answer.Print();
            }
        } else {
            Values.Print();
        }
        if ( bFromPlayer ) {
            printf( "] " );
        }
        printf( "]\n" );
        return;
    }
    Data->Print();
    printf( "\n" );
}
