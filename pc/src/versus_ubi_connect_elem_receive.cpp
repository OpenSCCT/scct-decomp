// versus_ubi_connect_elem_receive.cpp -- reads the messages a connection of the ubi.com online
// library got over its stream

#include "versus_ubi_connect_elem.h"

// clConnectElem::ReceiveMessages: decodes every whole message the stream brought.
// Returns false for bytes that are not a message, an unknown kind or a failed decode.
bool clConnectElem::ReceiveMessages()
{
    unsigned Available = 0;

    for ( ;; ) {
        if ( Tcp != 0 ) {
            Available = Tcp->Incoming.Used;
        }
        if ( Available < UBI_SERVICE_HEADER_SIZE ) {
            break;
        }
        if ( Available > UBI_GAME_HEADER_SIZE ) {
            Available = UBI_GAME_HEADER_SIZE;
        }

        unsigned char Header[8];

        if ( Tcp != 0 && !Tcp->Incoming.Peek( Available, (char*)Header ) ) {
            break;
        }

        int Size = UbiMessageHeader::GetSize( (UbiMessageHeader*)Header );

        if ( !IsMessageSizeValid( Header, Available ) ) {
            UbiDebugPrint( "The Message format is not correct\n" );
            return false;
        }
        if ( Tcp != 0 && Tcp->Incoming.Used < Size ) {
            break;
        }

        unsigned char* Bytes = (unsigned char*)UbiAllocate( Size );

        if ( Tcp != 0 && !Tcp->Incoming.Read( Size, (char*)Bytes ) ) {
            UbiDebugPrint( "Error: could not read the fifo.\n" );
            UbiRelease( Bytes );
            return false;
        }

        unsigned char Kind = GetMessageKind( Bytes );
        clMessage* Message = 0;

        switch ( Kind ) {
        case clMessage::Service:
            Message = new clGSMessage( Keys );
            if ( !Message->Decode( Bytes, Size ) ) {
                UbiDebugPrint( "Error decoding message\n" );
                UbiRelease( Bytes );
                delete Message;
                return false;
            }
            break;
        case clMessage::Game:
            Message = new clGameMessage( Keys );
            if ( !Message->Decode( Bytes, Size ) ) {
                UbiDebugPrint( "Error decoding message\n" );
                UbiRelease( Bytes );
                delete Message;
                return false;
            }
            break;
        case clMessage::EncryptedService:
            Message = new clGSEncryptMessage( Keys );
            if ( !Message->Decode( Bytes, Size ) ) {
                UbiDebugPrint( "Error decoding message\n" );
                UbiRelease( Bytes );
                delete Message;
                return false;
            }
            UbiDebugPrint( "Read Encrypted Message\n" );
            break;
        }
        if ( Message == 0 ) {
            UbiRelease( Bytes );
            return false;
        }
        Incoming.Insert( 0, Message );
        UbiRelease( Bytes );
    }
    return true;
}
