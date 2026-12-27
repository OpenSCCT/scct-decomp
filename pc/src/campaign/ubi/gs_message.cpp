// gs_message.cpp -- how a message from the ubi.com services is read
#include "cl_message.h"
#include "message_keys.h"

#include <stdio.h>

// clGSMessage::Encipher
void clGSMessage::Encipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
    unsigned* OutputSize )
{
    Keys->Encrypt( Bytes, Size, Output, OutputSize, UbiMessageKeys::UseSharedKey );
}

// clGSMessage::Decipher
void clGSMessage::Decipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
    unsigned* OutputSize )
{
    Keys->Decrypt( Bytes, Size, Output, OutputSize, UbiMessageKeys::UseSharedKey );
}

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

#define MESSAGE_NAME( Number, Text ) case Number: strcpy( Name, #Text ); break

// clGSMessage::GetTypeName: the name of a message type; an unknown one as its number.
void clGSMessage::GetTypeName( unsigned char OfType, char* Name )
{
    switch ( OfType ) {
    MESSAGE_NAME( 0x3a, STILLALIVE );
    MESSAGE_NAME( 0x37, KILLMODULE );
    MESSAGE_NAME( 0x26, GSSUCCESS );
    MESSAGE_NAME( 0x27, GSFAIL );
    MESSAGE_NAME( 0x01, NEWUSERREQUEST );
    MESSAGE_NAME( 0x02, CONNECTIONREQUEST );
    MESSAGE_NAME( 0x03, PLAYERNEW );
    MESSAGE_NAME( 0x04, DISCONNECTION );
    MESSAGE_NAME( 0x05, PLAYERREMOVED );
    MESSAGE_NAME( 0x07, NEWS );
    MESSAGE_NAME( 0x08, SEARCHPLAYER );
    MESSAGE_NAME( 0x09, REMOVEACCOUNT );
    MESSAGE_NAME( 0x0b, SERVERSLIST );
    MESSAGE_NAME( 0x7f, ROUTEURLIST );
    MESSAGE_NAME( 0x13, PLAYERINFO );
    MESSAGE_NAME( 0x0d, SESSIONLIST );
    MESSAGE_NAME( 0x0f, PLAYERLIST );
    MESSAGE_NAME( 0x36, NEWWAITMODULE );
    MESSAGE_NAME( 0x18, CHAT );
    MESSAGE_NAME( 0x14, CHATALL );
    MESSAGE_NAME( 0x16, CHATSESSION );
    MESSAGE_NAME( 0x15, CHATLIST );
    MESSAGE_NAME( 0x1a, CREATESESSION );
    MESSAGE_NAME( 0x1b, SESSIONNEW );
    MESSAGE_NAME( 0x1c, JOINSESSION );
    MESSAGE_NAME( 0x1f, JOINNEW );
    MESSAGE_NAME( 0x20, LEAVESESSION );
    MESSAGE_NAME( 0x21, JOINLEAVE );
    MESSAGE_NAME( 0x22, SESSIONREMOVE );
    MESSAGE_NAME( 0x3b, PING );
    MESSAGE_NAME( 0x2d, UPDATEPLAYERINFO );
    MESSAGE_NAME( 0x10, GETGROUPINFO );
    MESSAGE_NAME( 0x11, GROUPINFO );
    MESSAGE_NAME( 0x12, GETPLAYERINFO );
    MESSAGE_NAME( 0x61, ADVERTISEMENT );
    MESSAGE_NAME( 0x62, MODIFYUSER );
    MESSAGE_NAME( 0x63, STARTGAME );
    MESSAGE_NAME( 0x28, BEGINGAME );
    MESSAGE_NAME( 0xcd, BEGINCLIENTHOSTGAME );
    MESSAGE_NAME( 0x64, CHANGEVERSION );
    MESSAGE_NAME( 0x65, PAGER );
    MESSAGE_NAME( 0x66, LOGIN );
    MESSAGE_NAME( 0x67, PHOTO );
    MESSAGE_NAME( 0x68, LOGINARENA );
    MESSAGE_NAME( 0x30, MASTERCHANGED );
    MESSAGE_NAME( 0x33, UPDATESESSIONSTATE );
    MESSAGE_NAME( 0x94, GROUPDATA );
    MESSAGE_NAME( 0xcb, DEFERREDGAMESTARTED );
    MESSAGE_NAME( 0x6a, SQLCREATE );
    MESSAGE_NAME( 0x6c, SQLDELETE );
    MESSAGE_NAME( 0x6b, SQLSELECT );
    MESSAGE_NAME( 0x6d, SQLSET );
    MESSAGE_NAME( 0x6e, SQLSTAT );
    MESSAGE_NAME( 0x6f, SQLQUERY );
    MESSAGE_NAME( 0x3c, PLAYERKICK );
    MESSAGE_NAME( 0x3d, PLAYERMUTE );
    MESSAGE_NAME( 0x3e, ALLOWGAME );
    MESSAGE_NAME( 0x3f, FORBIDGAME );
    MESSAGE_NAME( 0x40, GAMELIST );
    MESSAGE_NAME( 0x41, UPDATEADVERTISMEMENTS );
    MESSAGE_NAME( 0x42, UPDATENEWS );
    MESSAGE_NAME( 0x43, VERSIONLIST );
    MESSAGE_NAME( 0x46, UPDATEDISTANTROUTERS );
    MESSAGE_NAME( 0x44, UPDATEVERSIONS );
    MESSAGE_NAME( 0x48, STAT_PLAYER );
    MESSAGE_NAME( 0x49, STAT_GAME );
    MESSAGE_NAME( 0x34, URGENTMESSAGE );
    MESSAGE_NAME( 0x4a, UPDATEFRIEND );
    MESSAGE_NAME( 0x4b, ADDFRIEND );
    MESSAGE_NAME( 0x4c, DELFRIEND );
    MESSAGE_NAME( 0x4d, LOGINWAITMODULE );
    MESSAGE_NAME( 0x4e, LOGINFRIENDS );
    MESSAGE_NAME( 0x4f, ADDIGNOREFRIEND );
    MESSAGE_NAME( 0x50, DELIGNOREFRIEND );
    MESSAGE_NAME( 0x51, STATUSCHANGE );
    MESSAGE_NAME( 0x52, JOINARENA );
    MESSAGE_NAME( 0x53, LEAVEARENA );
    MESSAGE_NAME( 0x54, IGNORELIST );
    MESSAGE_NAME( 0x55, IGNOREFRIEND );
    MESSAGE_NAME( 0x56, GETARENA );
    MESSAGE_NAME( 0x57, GETSESSION );
    MESSAGE_NAME( 0x58, PAGEPLAYER );
    MESSAGE_NAME( 0x59, FRIENDLIST );
    MESSAGE_NAME( 0x5a, PEERMSG );
    MESSAGE_NAME( 0x5b, PEERPLAYER );
    MESSAGE_NAME( 0x5c, DISCONNECTFRIENDS );
    MESSAGE_NAME( 0x5d, JOINWAITMODULE );
    MESSAGE_NAME( 0x5e, LOGINSESSION );
    MESSAGE_NAME( 0x5f, DISCONNECTSESSION );
    MESSAGE_NAME( 0x85, CHANGEFRIEND );
    MESSAGE_NAME( 0x8d, ARENANEW );
    MESSAGE_NAME( 0x8f, NEWBASICGROUP );
    MESSAGE_NAME( 0x90, ARENAREMOVED );
    MESSAGE_NAME( 0x91, DELETEBASICGROUP );
    MESSAGE_NAME( 0x83, DISTANCEVECTOR );
    MESSAGE_NAME( 0x84, WRAPPEDMESSAGE );
    MESSAGE_NAME( 0x60, PLAYERDISCONNECT );
    MESSAGE_NAME( 0x86, NEWRELFRIEND );
    MESSAGE_NAME( 0x87, DELRELFRIEND );
    MESSAGE_NAME( 0x88, NEWIGNOREFRIEND );
    MESSAGE_NAME( 0x89, DELETEIGNOREFRIEND );
    MESSAGE_NAME( 0x8a, ARENACONNECTION );
    MESSAGE_NAME( 0x8b, ARENADISCONNECTION );
    MESSAGE_NAME( 0x8c, ARENAWAITMODULE );
    MESSAGE_NAME( 0x92, SESSIONSBEGIN );
    MESSAGE_NAME( 0x9e, ROUTERPLAYERNEW );
    MESSAGE_NAME( 0x97, ARENA_MESSAGE );
    MESSAGE_NAME( 0xa6, UPDATEPLAYERPING );
    MESSAGE_NAME( 0x9d, ARENALISTREQUEST );
    MESSAGE_NAME( 0x9f, BASEGROUPREQUEST );
    MESSAGE_NAME( 0xb3, SLEEP );
    MESSAGE_NAME( 0xb4, WAKEUP );
    MESSAGE_NAME( 0xb5, SYSTEMPAGE );
    MESSAGE_NAME( 0xbd, SESSIONOPEN );
    MESSAGE_NAME( 0xbe, SESSIONCLOSE );
    MESSAGE_NAME( 0xa9, UPDATEGROUPSIZE );
    MESSAGE_NAME( 0xca, UPDATEGROUPPING );
    MESSAGE_NAME( 0x47, ADMINLOGIN );
    MESSAGE_NAME( 0xc7, GETPERSISTANTGROUPINFO );
    MESSAGE_NAME( 0xd4, GROUPSZDATA );
    MESSAGE_NAME( 0xd3, SETGROUPSZDATA );
    MESSAGE_NAME( 0xc0, LOGINCLANMANAGER );
    MESSAGE_NAME( 0xc1, DISCONNECTCLANMANAGER );
    MESSAGE_NAME( 0xc2, CLANMANAGERPAGE );
    MESSAGE_NAME( 0xc3, UPDATECLANPLAYER );
    MESSAGE_NAME( 0xc4, PLAYERCLANS );
    MESSAGE_NAME( 0xd1, LOBBY_MSG );
    MESSAGE_NAME( 0xd2, LOBBYSERVERLOGIN );
    default:
        sprintf( Name, "%d", OfType );
    }
}

#undef MESSAGE_NAME

// clMessage::Print: writes nothing.
void clMessage::Print()
{
}

// clMessage::Format: writes nothing.
void clMessage::Format( clDataText& Output )
{
}

// clGSMessage::Print: writes the type of the message and its data to the console.
void clGSMessage::Print()
{
    char Name[0x80];
    unsigned short DataType;
    unsigned short AnsweredType;            // guess: only its first byte is set for a message

    GetTypeName( Type, Name );
    printf( "[%s] ", Name );
    if ( Type == MESSAGE_SUCCESS || Type == MESSAGE_FAILURE ) {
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
    if ( Type == MESSAGE_LOBBY ) {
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
        if ( DataType == MESSAGE_SUCCESS || DataType == MESSAGE_FAILURE ) {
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

// clGSEncryptMessage::Encipher
void clGSEncryptMessage::Encipher( const unsigned char* Bytes, unsigned Size,
    unsigned char* Output, unsigned* OutputSize )
{
    Keys->Encrypt( Bytes, Size, Output, OutputSize, UbiMessageKeys::UseOwnKey );
}

// clGSEncryptMessage::Decipher
void clGSEncryptMessage::Decipher( const unsigned char* Bytes, unsigned Size,
    unsigned char* Output, unsigned* OutputSize )
{
    Keys->Decrypt( Bytes, Size, Output, OutputSize, UbiMessageKeys::UseOwnKey );
}
