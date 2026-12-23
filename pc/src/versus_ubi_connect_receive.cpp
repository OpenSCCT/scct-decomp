// versus_ubi_connect_receive.cpp -- reads the messages of the ubi.com library's connection

#include "versus_ubi_link.h"

enum {
    MaxMessagesPerRead = 100
};

// DecodeMessage: decodes a message from its bytes. Releases both if that fails.
// The helper and its name are inferred: the compiler expanded it in both cases of the switch.
inline bool DecodeMessage( clMessage* Message, unsigned char* Data, int Size )
{
    if ( !Message->Decode( Data, Size ) ) {
        UbiDebugPrint( "Error decoding message\n" );
        delete Message;
        UbiRelease( Data );
        return false;
    }
    return true;
}

// clSRPGSConnect::ReceiveMessages: decodes the messages that arrived whole.
bool clSRPGSConnect::ReceiveMessages()
{
    unsigned char Header[8];
    unsigned int Count = 0;

    do {
        if ( !Link->Read( Header, UBI_GAME_HEADER_SIZE, true ) ) {
            return true;
        }

        int Size = UbiMessageHeader::GetSize( (UbiMessageHeader*)Header );
        unsigned char* Data = (unsigned char*)UbiAllocate( Size );

        if ( !Link->Read( Data, Size, false ) ) {
            UbiRelease( Data );
            return true;
        }
        ++Count;

        clMessage* Message;
        unsigned char Kind = GetMessageKind( Data );

        switch ( Kind ) {
        case clMessage::Service:
            Message = new clGSMessage( Keys );
            if ( !DecodeMessage( Message, Data, Size ) ) {
                return false;
            }
            break;
        case clMessage::Game:
            Message = new clGameMessage( Keys );
            if ( !DecodeMessage( Message, Data, Size ) ) {
                return false;
            }
            break;
        default:
            UbiRelease( Data );
            return false;
        }
        if ( !Incoming.Append( Message ) ) {
            UbiDebugPrint( "Error decoding message\n" );
            UbiRelease( Data );
            return false;
        }
        UbiRelease( Data );
    } while ( Count <= MaxMessagesPerRead );
    return true;
}
