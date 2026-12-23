// versus_cl_message.cpp -- the messages of the ubi.com online library: their header, their
// construction and the bytes of a game's message
#include <stdio.h>

#include "versus_cl_message.h"

extern "C" __declspec( dllimport ) unsigned long __stdcall htonl( unsigned long HostLong );
extern "C" __declspec( dllimport ) unsigned long __stdcall ntohl( unsigned long NetLong );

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

// clGSEncryptMessage::clGSEncryptMessage
clGSEncryptMessage::clGSEncryptMessage( UbiMessageKeys* InKeys, unsigned char InType,
    unsigned char InPriority, unsigned char InSender, unsigned char InReceiver,
    const clDataList* InData )
    : clGSMessage( InKeys, InType, InPriority, InSender, InReceiver, InData )
{
    MessageKind = EncryptedService;
}

// clGSEncryptMessage::clGSEncryptMessage
clGSEncryptMessage::clGSEncryptMessage( UbiMessageKeys* InKeys )
    : clGSMessage( InKeys )
{
    MessageKind = EncryptedService;
}
