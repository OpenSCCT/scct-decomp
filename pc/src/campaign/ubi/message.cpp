// message.cpp -- the messages of the ubi.com online library: their header, their
// construction and the bytes of a game's message

#include <stdio.h>

#include "cl_message.h"
#include "cl_message_queue.h"
#include "text_numbers.h"
#include <string.h>
#include "network_order.h"

enum { UBI_MAX_MESSAGE_SIZE = 3000000 };

// UbiMessageHeader::GetSize
unsigned long __stdcall UbiMessageHeader::GetSize( UbiMessageHeader* Header )
{
    unsigned long Size = 0;

    memcpy( (unsigned char*)&Size + 1, Header->Size, sizeof( Header->Size ) );
    return ntohl( Size );
}

// GetMessageKind
unsigned char __stdcall GetMessageKind( const unsigned char* Bytes )
{
    return ( (UbiMessageHeader*)Bytes )->Flags >> 6;
}

// UbiMessageHeader::GetPriority
int __stdcall UbiMessageHeader::GetPriority( UbiMessageHeader* Header )
{
    return Header->Flags & UBI_PRIORITY_FIELD;
}

// UbiMessageHeader::GetType
unsigned char __stdcall UbiMessageHeader::GetType( UbiMessageHeader* Header )
{
    return Header->Type;
}

// UbiMessageHeader::GetSender
int __stdcall UbiMessageHeader::GetSender( UbiMessageHeader* Header )
{
    return Header->Addresses >> 4;
}

// UbiMessageHeader::GetReceiver
int __stdcall UbiMessageHeader::GetReceiver( UbiMessageHeader* Header )
{
    return Header->Addresses & 0xf;
}

// UbiMessageHeader::GetPlayer: the number that a game's message has in place of the addresses.
unsigned short __stdcall UbiMessageHeader::GetPlayer( UbiMessageHeader* Header )
{
    return *(unsigned short*)&Header->Addresses;
}

// UbiMessageHeader::SetSize
void __stdcall UbiMessageHeader::SetSize( UbiMessageHeader* Header, unsigned long Size )
{
    Size = htonl( Size );
    memcpy( Header->Size, (unsigned char*)&Size + 1, sizeof( Header->Size ) );
}

// UbiMessageHeader::SetKind
void __stdcall UbiMessageHeader::SetKind( UbiMessageHeader* Header, unsigned char Kind )
{
    Header->Flags = ( Header->Flags & UBI_PRIORITY_MASK ) | ( Kind << 6 );
}

// UbiMessageHeader::SetPriority: keeps only whether the message may make room for a newer one.
void __stdcall UbiMessageHeader::SetPriority( UbiMessageHeader* Header, unsigned char Priority )
{
    Header->Flags |= Priority & UBI_PRIORITY_REPLACE;
}

// UbiMessageHeader::SetType
void __stdcall UbiMessageHeader::SetType( UbiMessageHeader* Header, unsigned char Type )
{
    Header->Type = Type;
}

// UbiMessageHeader::SetSender
void __stdcall UbiMessageHeader::SetSender( UbiMessageHeader* Header, unsigned char Sender )
{
    Header->Addresses = ( Sender << 4 ) | ( Header->Addresses & 0xf );
}

// UbiMessageHeader::SetReceiver
void __stdcall UbiMessageHeader::SetReceiver( UbiMessageHeader* Header, unsigned char Receiver )
{
    Header->Addresses &= 0xf0;
    Header->Addresses |= Receiver & 0xf;
}

// IsMessageSizeValid: rejects a buffer shorter than a header and a header whose size is out of
// range.
bool __stdcall IsMessageSizeValid( const unsigned char* Bytes, int Size )
{
    int MessageSize;

    if ( Size < UBI_SERVICE_HEADER_SIZE ) {
        return false;
    }
    MessageSize = UbiMessageHeader::GetSize( (UbiMessageHeader*)Bytes );
    if ( MessageSize > UBI_MAX_MESSAGE_SIZE ) {
        printf( "On a lSize>MAXMESSAGESIZE\n" );
        return false;
    }
    if ( MessageSize < UBI_SERVICE_HEADER_SIZE ) {
        printf( "On a lSize<GSHEADERSIZE\n" );
        return false;
    }
    return true;
}

// clGSMessage::clGSMessage: a message of its own copy of the data, or of an empty list.
clGSMessage::clGSMessage( UbiMessageKeys* InKeys, unsigned char InType,
    unsigned char InPriority, unsigned char InSender, unsigned char InReceiver,
    const clDataList* InData )
    : clMessage( InKeys )
{
    MessageKind = Service;
    Type = InType;
    Priority = InPriority;
    Sender = InSender;
    Receiver = InReceiver;
    if ( InData != 0 ) {
        Data = new clDataList( *InData );
    } else {
        Data = new clDataList;
    }
}

// clGSMessage::clGSMessage: a message that Decode is going to fill.
clGSMessage::clGSMessage( UbiMessageKeys* InKeys )
    : clMessage( InKeys )
{
    MessageKind = Service;
    Sender = 0;
    Receiver = 0;
    Data = 0;
}

// clGSMessage::~clGSMessage
clGSMessage::~clGSMessage()
{
    delete Data;
}

// clGameMessage::clGameMessage: a message of its own copy of the bytes.
clGameMessage::clGameMessage( UbiMessageKeys* InKeys, unsigned short InPlayer,
    unsigned char InType, unsigned char InPriority, const unsigned char* InBytes,
    unsigned InSize )
    : clMessage( InKeys )
{
    MessageKind = Game;
    Type = InType;
    Priority = InPriority;
    Player = InPlayer;
    Bytes = (unsigned char*)UbiAllocate( InSize );
    memcpy( Bytes, InBytes, InSize );
    Size = InSize;
}

// clGameMessage::clGameMessage: a copy.
clGameMessage::clGameMessage( const clGameMessage& Other )
    : clMessage( Other )
{
    Player = Other.Player;
    Size = Other.Size;
    Bytes = (unsigned char*)UbiAllocate( Size );
    memcpy( Bytes, Other.Bytes, Size );
}

// clGameMessage::clGameMessage: a message that Decode is going to fill.
clGameMessage::clGameMessage( UbiMessageKeys* InKeys )
    : clMessage( InKeys )
{
    MessageKind = Game;
    Type = 0;
    Priority = 0;
    Player = 0;
    Bytes = 0;
}

// clGameMessage::~clGameMessage
clGameMessage::~clGameMessage()
{
    if ( Bytes != 0 ) {
        UbiRelease( Bytes );
    }
}

// clGameMessage::Assign: takes over another message. Its keys and its kind stay.
void clGameMessage::Assign( const clGameMessage& Other )
{
    Type = Other.Type;
    Priority = Other.Priority;
    Player = Other.Player;
    Size = Other.Size;
    if ( Bytes != 0 ) {
        UbiRelease( Bytes );
    }
    Bytes = (unsigned char*)UbiAllocate( Size );
    memcpy( Bytes, Other.Bytes, Size );
}

// clGameMessage::Encode: the whole message as bytes; the caller releases them.
unsigned char* clGameMessage::Encode( unsigned* OutputSize )
{
    unsigned char* Enciphered;
    unsigned EncipheredSize;
    UbiMessageHeader* Header;
    unsigned char* Output;

    Encipher( Bytes, Size, 0, &EncipheredSize );
    Enciphered = (unsigned char*)UbiAllocate( EncipheredSize );
    Encipher( Bytes, Size, Enciphered, &EncipheredSize );
    *OutputSize = EncipheredSize + UBI_GAME_HEADER_SIZE;
    Header = (UbiMessageHeader*)UbiAllocate( UBI_GAME_HEADER_SIZE );
    memset( Header, 0, UBI_GAME_HEADER_SIZE );
    UbiMessageHeader::SetSize( Header, *OutputSize );
    UbiMessageHeader::SetKind( Header, MessageKind );
    UbiMessageHeader::SetPriority( Header, Priority );
    UbiMessageHeader::SetType( Header, Type );
    UbiMessageHeader::SetPlayer( Header, Player );
    Output = (unsigned char*)UbiAllocate( *OutputSize );
    memcpy( Output, Header, UBI_GAME_HEADER_SIZE );
    memcpy( Output + UBI_GAME_HEADER_SIZE, Enciphered, EncipheredSize );
    UbiRelease( Header );
    UbiRelease( Enciphered );
    return Output;
}

// clGameMessage::Encipher: a game's messages are not enciphered.
void clGameMessage::Encipher( const unsigned char* InBytes, unsigned InSize,
    unsigned char* Output, unsigned* OutputSize )
{
    if ( Output == 0 ) {
        *OutputSize = InSize;
        return;
    }
    if ( *OutputSize == InSize ) {
        memcpy( Output, InBytes, *OutputSize );
    }
}

// clGameMessage::Decipher
void clGameMessage::Decipher( const unsigned char* InBytes, unsigned InSize,
    unsigned char* Output, unsigned* OutputSize )
{
    if ( Output == 0 ) {
        *OutputSize = InSize;
        return;
    }
    if ( *OutputSize == InSize ) {
        memcpy( Output, InBytes, *OutputSize );
    }
}

// clGameMessage::Decode: reads a message from its bytes. The header's getters stand in the same
// file because the compiler keeps a register across their calls that it knows they leave alone.
bool clGameMessage::Decode( const unsigned char* InBytes, unsigned InSize )
{
    UbiMessageHeader* Header = (UbiMessageHeader*)InBytes;
    unsigned WholeSize;

    if ( InSize < UBI_GAME_HEADER_SIZE ) {
        return false;
    }
    WholeSize = UbiMessageHeader::GetSize( Header );
    if ( WholeSize != InSize ) {
        return false;
    }
    Priority = UbiMessageHeader::GetPriority( Header );
    Type = UbiMessageHeader::GetType( Header );
    Player = UbiMessageHeader::GetPlayer( Header );
    Decipher( InBytes + UBI_GAME_HEADER_SIZE, WholeSize - UBI_GAME_HEADER_SIZE, 0, &Size );
    Bytes = (unsigned char*)UbiAllocate( Size );
    Decipher( InBytes + UBI_GAME_HEADER_SIZE, WholeSize - UBI_GAME_HEADER_SIZE, Bytes, &Size );
    return true;
}

// clGameMessage::GetReceiverName: the name of whom a message is for; an unknown kind as its
// number.
void clGameMessage::GetReceiverName( unsigned char Kind, char* Name )
{
    switch ( Kind ) {
    case 5:
        sprintf( Name, "SENDTOALLPLAYERS" );
        break;
    case 1:
        sprintf( Name, "SENDTOOTHERPLAYERS" );
        break;
    case 2:
        sprintf( Name, "SENDTOPLAYERGROUP" );
        break;
    case 3:
        sprintf( Name, "SENDTOPLAYER" );
        break;
    case 4:
        sprintf( Name, "SENDTOSERVER" );
        break;
    default:
        sprintf( Name, "%d", Kind );
    }
}

// clGameMessage::GetEventName: the name of the event, which is the first byte of the message; an
// unknown one as its number.
void clGameMessage::GetEventName( char* Name )
{
    switch ( *Bytes ) {
    case 250:
        sprintf( Name, "EVENT_REGISTER" );
        break;
    case 249:
        sprintf( Name, "EVENT_OWNID" );
        break;
    case 243:
        sprintf( Name, "EVENT_NEWPLAYER" );
        break;
    case 242:
        sprintf( Name, "EVENT_PLAYERLEFT" );
        break;
    case 241:
        sprintf( Name, "EVENT_NEWMASTER" );
        break;
    case 240:
        sprintf( Name, "EVENT_SERVERTIME" );
        break;
    case 239:
        sprintf( Name, "EVENT_PLAYERINFOS" );
        break;
    default:
        sprintf( Name, "%d", *Bytes );
    }
}

// clGameMessage::Print: writes the receiver, the event, the sender and every byte to the console.
void clGameMessage::Print()
{
    char Name[128];
    unsigned int i;

    GetReceiverName( Type, Name );
    printf( "%s:", Name );
    GetEventName( Name );
    printf( "%s:   ", Name );
    printf( "  Sender=%d", (short)Player );
    printf( "  Message=" );
    for ( i = 0; i < Size; i++ ) {
        printf( "%d-", Bytes[i] );
    }
    printf( "\n" );
}

// clGameMessage::Format: adds what Print writes to a text.
void clGameMessage::Format( clDataText& Output )
{
    char Name[128];
    unsigned int i;

    GetReceiverName( Type, Name );
    Output << Name << ":";
    GetEventName( Name );
    Output << Name << ":   ";
    Output << "  Sender=" << (short)Player;
    Output << "  Message=";
    for ( i = 0; i < Size; i++ ) {
        Output << Bytes[i] << "-";
    }
    Output << "\n";
}

// clGameMessage::PrintHeader: writes the sender and the type to the console.
void clGameMessage::PrintHeader()
{
    printf( "------- Game Message --------\n" );
    printf( "Sender= %d\n", (short)Player );
    printf( "Type:%d\n", Type );
    printf( "Message: " );
}

// clGSEncryptMessage::clGSEncryptMessage
clGSEncryptMessage::clGSEncryptMessage( UbiMessageKeys* InKeys, unsigned char InType,
    unsigned char InPriority, unsigned char InSender, unsigned char InReceiver,
    const clDataList* InData )
    : clGSMessage( InKeys, InType, InPriority, InSender, InReceiver, InData )
{
    MessageKind = EncryptedService;
}

// clGSEncryptMessage::clGSEncryptMessage: a copy of a message with other keys.
clGSEncryptMessage::clGSEncryptMessage( UbiMessageKeys* InKeys, const clGSMessage& Other )
    : clGSMessage( InKeys, Other )
{
    MessageKind = EncryptedService;
}

// clGSEncryptMessage::clGSEncryptMessage: a copy of a message.
clGSEncryptMessage::clGSEncryptMessage( const clGSMessage& Other )
    : clGSMessage( Other )
{
    MessageKind = EncryptedService;
}

// clGSEncryptMessage::clGSEncryptMessage
clGSEncryptMessage::clGSEncryptMessage( UbiMessageKeys* InKeys )
    : clGSMessage( InKeys )
{
    MessageKind = EncryptedService;
}

class clConnectElem;

template class clPointerList<clGameMessage*>;
template class clPointerList<clSendElement*>;
template class clPointerList<clRcvElement*>;
template class _STL::_List_base<clConnectElem*, ExtAlloc::Allocator<clConnectElem*> >;

// clRcvElement::clRcvElement
clRcvElement::clRcvElement( unsigned char InKind, unsigned char InPriority, short InId,
    clMessage* InMessage )
{
    Kind = InKind;
    Priority = InPriority;
    Id = InId;
    Message = InMessage;
}

// clRcvElement::~clRcvElement
clRcvElement::~clRcvElement()
{
    delete Message;
}

// clRcvElement::Print: writes what is known of the message to the console.
void clRcvElement::Print()
{
    clGSMessage* Service;

    printf( "------------ Message ---------\n" );
    switch ( Kind ) {
    case clMessage::Service:
        printf( "Type:  GAMESERVICE\n" );
        Service = (clGSMessage*)Message;
        Service->Data->Print();
        break;
    case clMessage::Game:
        printf( "Type:  GAME\n" );
        break;
    }
    printf( "Priorite: %d", Priority & UBI_PRIORITY_MASK );
    if ( Priority & UBI_PRIORITY_REPLACE ) {
        printf( "    Ecrasement:  OUI\n" );
    } else {
        printf( "   Ecrasement:  NON\n" );
    }
    printf( "Identificateur: %d\n", Id );
}

// clRcvMsgQueue::clRcvMsgQueue
clRcvMsgQueue::clRcvMsgQueue()
{
    Total = 0;
}

// clRcvMsgQueue::Insert: puts a message behind the ones of a higher priority. A message that
// may be replaced makes room for a new one of the same kind, priority and number.
bool clRcvMsgQueue::Insert( short Id, clMessage* Message )
{
    clRcvElement* Element = new clRcvElement( Message->MessageKind, Message->Priority, Id,
        Message );
    unsigned char Priority = Message->Priority & UBI_PRIORITY_MASK;
    bool bReplaces = ( Message->Priority & UBI_PRIORITY_REPLACE ) > 0;
    bool bDone = false;
    iterator Position;

    for ( Position = begin(); Position != end() && !bDone; ) {
        clRcvElement* Other = *Position;

        bool bSameKind = Message->MessageKind == Other->Kind;
        bool bSamePriority = Priority == ( Other->Priority & UBI_PRIORITY_MASK );
        bool bSameId = Id == Other->Id;
        bool bReplaceable = ( Other->Priority & UBI_PRIORITY_REPLACE ) > 0;

        if ( bSameKind & bSamePriority & bSameId & bReplaceable ) {
            Position = Erase( Position );
            Total--;
            bDone = true;
        } else {
            ++Position;
        }
    }

    bool bFound = false;

    bDone = false;
    for ( Position = begin(); Position != end() && !bDone; ++Position ) {
        clRcvElement* Other = *Position;
        unsigned char OtherPriority = Other->Priority & UBI_PRIORITY_MASK;
        bool bOtherReplaces = ( Other->Priority & UBI_PRIORITY_REPLACE ) > 0;
        bool bBefore = Priority > OtherPriority;

        if ( !bBefore && Priority == OtherPriority ) {
            bBefore = bReplaces > bOtherReplaces;
            if ( !bBefore && bReplaces == bOtherReplaces ) {
                bBefore = Id > Other->Id;
            }
        }
        if ( bFound ) {
            if ( !bBefore ) {
                insert( Position, Element );
                bDone = true;
            }
        } else if ( bBefore ) {
            bFound = true;
        }
    }
    if ( !bDone ) {
        push_back( Element );
    }
    Total++;
    return true;
}

// clRcvMsgQueue::Append: puts a message at the end.
bool clRcvMsgQueue::Append( clMessage* Message )
{
    clRcvElement* Element = new clRcvElement( Message->MessageKind, Message->Priority, 0,
        Message );

    push_back( Element );
    Total = size();
    return true;
}

// clRcvMsgQueue::Take: unlinks the first message and hands it over.
clMessage* clRcvMsgQueue::Take()
{
    if ( !empty() ) {
        iterator First = begin();
        clMessage* Message = ( *First )->Message;

        ( *First )->Message = 0;
        Erase( First );
        Total--;
        return Message;
    }
    return 0;
}

// clRcvMsgQueue::Print
void clRcvMsgQueue::Print()
{
    printf( "************ Contenu de RcvMsgQueue ***********\n" );
    for ( iterator Position = begin(); Position != end(); ++Position ) {
        ( *Position )->Print();
    }
    printf( "Nombre d'elements: %d\n", (unsigned short)Total );
}

// clSendElement::clSendElement
clSendElement::clSendElement( unsigned char InKind, unsigned char InPriority, short InId,
    unsigned char* InBytes, int InSize )
{
    Kind = InKind;
    Priority = InPriority;
    Id = InId;
    Bytes = InBytes;
    Size = InSize;
}

// clSendElement::Print: writes what is known of the message to the console.
void clSendElement::Print()
{
    printf( "------------ Message ---------\n" );
    switch ( Kind ) {
    case clMessage::Service:
        printf( "Type:  GAMESERVICE\n" );
        PrintData( Bytes + UBI_SERVICE_HEADER_SIZE, Size - UBI_SERVICE_HEADER_SIZE );
        break;
    case clMessage::Game:
        printf( "Type:  GAME\n" );
        break;
    }
    printf( "Priorite: %d", Priority & UBI_PRIORITY_MASK );
    if ( Priority & UBI_PRIORITY_REPLACE ) {
        printf( "    Ecrasement:  OUI\n" );
    } else {
        printf( "   Ecrasement:  NON\n" );
    }
    printf( "Identificateur: %d\n", Id );
    printf( "Taille du message: %d\n", Size );
}

// clSendMsgQueue::clSendMsgQueue
clSendMsgQueue::clSendMsgQueue()
{
    Total = 0;
}

// clSendMsgQueue::Insert: puts a message behind the ones of a higher priority. A message that
// may be replaced makes room for a new one of the same kind, priority and number.
bool clSendMsgQueue::Insert( short Id, clMessage* Message )
{
    unsigned Size;
    unsigned char* Bytes = Message->Encode( &Size );
    clSendElement* Element = new clSendElement( Message->MessageKind, Message->Priority, Id,
        Bytes, Size );
    unsigned char Priority = Message->Priority & UBI_PRIORITY_MASK;
    bool bReplaces = ( Message->Priority & UBI_PRIORITY_REPLACE ) > 0;
    bool bDone = false;
    iterator Position;

    for ( Position = begin(); Position != end() && !bDone; ) {
        clSendElement* Other = *Position;

        bool bSameKind = Message->MessageKind == Other->Kind;
        bool bSamePriority = Priority == ( Other->Priority & UBI_PRIORITY_MASK );
        bool bSameId = Id == Other->Id;
        bool bReplaceable = ( Other->Priority & UBI_PRIORITY_REPLACE ) > 0;

        if ( bSameKind & bSamePriority & bSameId & bReplaceable ) {
            Position = Erase( Position );
            Total--;
            bDone = true;
        } else {
            ++Position;
        }
    }

    bool bFound = false;

    bDone = false;
    for ( Position = begin(); Position != end() && !bDone; ++Position ) {
        clSendElement* Other = *Position;
        unsigned char OtherPriority = Other->Priority & UBI_PRIORITY_MASK;
        bool bOtherReplaces = ( Other->Priority & UBI_PRIORITY_REPLACE ) > 0;
        bool bBefore = Priority > OtherPriority;

        if ( !bBefore && Priority == OtherPriority ) {
            bBefore = bReplaces > bOtherReplaces;
            if ( !bBefore && bReplaces == bOtherReplaces ) {
                bBefore = Id >= Other->Id;
            }
        }
        if ( bFound && !bBefore ) {
            insert( Position, Element );
            bDone = true;
        } else if ( bBefore ) {
            bFound = true;
        }
    }
    if ( !bDone ) {
        push_back( Element );
    }
    Total++;
    return true;
}

// clSendMsgQueue::Append: puts a message at the end.
bool clSendMsgQueue::Append( clMessage* Message )
{
    unsigned Size;
    unsigned char* Bytes = Message->Encode( &Size );
    clSendElement* Element = new clSendElement( Message->MessageKind, Message->Priority, 0,
        Bytes, Size );

    push_back( Element );
    Total = size();
    return true;
}

// clSendMsgQueue::RemoveSent: removes the messages whose bytes were sent completely.
bool clSendMsgQueue::RemoveSent( int SentSize )
{
    int Removed = 0;
    iterator Position = begin();

    while ( Position != end() && Removed <= SentSize ) {
        Removed += ( *Position )->Size;
        if ( Removed <= SentSize ) {
            Position = Erase( Position );
            Total--;
        }
    }
    return true;
}

// clSendMsgQueue::Print
void clSendMsgQueue::Print()
{
    printf( "************ Contenu de SendMsgQueue ***********\n" );
    for ( iterator Position = begin(); Position != end(); ++Position ) {
        ( *Position )->Print();
    }
}

// PrintBytes: writes bytes to the console as numbers.
void __stdcall PrintBytes( const unsigned char* Bytes, int Size )
{
    for ( int i = 0; i < Size; i++ ) {
        printf( "%d-", Bytes[i] );
    }
    printf( "\n" );
}

// UbiMessageHeader::SetPlayer: a game's message has the player's number in place of the addresses.
void __stdcall UbiMessageHeader::SetPlayer( UbiMessageHeader* Header, unsigned short Player )
{
    *(unsigned short*)&Header->Addresses = Player;
}

// clSendElement::~clSendElement
clSendElement::~clSendElement()
{
    if ( Bytes != 0 ) {
        UbiRelease( Bytes );
    }
}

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
