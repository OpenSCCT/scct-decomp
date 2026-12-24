// irc_names.cpp -- the names of the chat rooms and the scrambled names of the players

#include "irc_client.h"

#include <stdio.h>
#include <string.h>

// All names are invented.

#define NAME_DIGITS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"
#define FIRST_NAME_KEY \
    "0dcfc7b53ea85a9602f714ba64d4bc8fa5a56b9b445cf7a75bab413a3cd26eb9196948c2729b0f1a8e22d219" \
    "b145a57ef46917a519"
#define SECOND_NAME_KEY \
    "182a6e8a32e237164360f47f1dc1459dc3059ee400819891686412565ea4cd8cce53b129f5"

// MakeChatChannel
char* __stdcall MakeChatChannel( char* Out, int ChannelId )
{
    sprintf( Out, "%s%d", "#GrpChnId", ChannelId );
    return Out;
}

// MakeLobbyChannel
char* __stdcall MakeLobbyChannel( char* Out, int LobbyId, int GroupId )
{
    sprintf( Out, "%s%d.%d", "#LobbyGrp", LobbyId, GroupId );
    return Out;
}

// MakePrivateChannel
char* __stdcall MakePrivateChannel( char* Out, int GroupId )
{
    sprintf( Out, "%s%d", "#PrvGroup", GroupId );
    return Out;
}

// MakeIrcAnswer: mixes the nick, the password and the server's number with two keys.
char* __stdcall MakeIrcAnswer(
    char* Out, int Size, int Challenge, const char* Nick, const char* Password )
{
    char Digits[] = NAME_DIGITS;
    char FirstKey[] = "ghds8gdsg4o320fw90ge90g34jgwaj4gwj4g90asjg9sj49agj940asga";
    char SecondKey[] = "hgf8hsdgh84h98ashf230w20j0th934n923h";
    unsigned int DigitCount = strlen( Digits );
    unsigned int FirstLength = strlen( FirstKey );
    unsigned int SecondLength = strlen( SecondKey );

    if ( Challenge < 0 && !Nick && !Password ) {
        *Out = 0;
    } else {
        sprintf( Out, "%s%s%08x", Nick, Password, Challenge );
        Out[Size - 1] = 0;

        unsigned int i = 0;
        unsigned int Length = strlen( Out );

        for ( ; i < Length; i++ ) {
            Out[i] = Digits[( Out[i] ^ SecondKey[i % SecondLength] ^ FirstKey[i % FirstLength] )
                % DigitCount];
        }
    }
    return Out;
}

// ScrambleName: writes two characters for each one of the name.
char* __stdcall ScrambleName( char* Out, const char* Name )
{
    char Digits[] = NAME_DIGITS;
    char FirstKey[] = FIRST_NAME_KEY;
    char SecondKey[] = SECOND_NAME_KEY;
    unsigned int DigitCount = strlen( Digits );
    unsigned int FirstLength = strlen( FirstKey );
    unsigned int SecondLength = strlen( SecondKey );

    if ( Name || Out ) {
        unsigned int i = 0;
        unsigned int j = 0;
        unsigned int Length = strlen( Name );

        for ( ; i < Length; i++ ) {
            Out[j] = SecondKey[i % SecondLength] ^ FirstKey[i % FirstLength] ^ Name[i];
            Out[j + 1] = Digits[Out[j] % DigitCount];
            Out[j] = Digits[Out[j] / DigitCount];
            j += 2;
        }
        Out[j] = 0;
    }
    return Out;
}

// FindNameDigit: the place of a character among the digits of a scrambled name.
int __stdcall FindNameDigit( char Digit )
{
    if ( Digit >= 'A' && Digit <= 'Z' ) {
        return Digit - 'A';
    }
    if ( Digit >= 'a' && Digit <= 'z' ) {
        return Digit - 'a' + 26;
    }
    if ( Digit >= '0' && Digit <= '9' ) {
        return Digit - '0' + 52;
    }
    return 0;
}

// UnscrambleName: the other way round.
char* __stdcall UnscrambleName( char* Out, const char* Name )
{
    char Digits[] = NAME_DIGITS;
    char FirstKey[] = FIRST_NAME_KEY;
    char SecondKey[] = SECOND_NAME_KEY;
    unsigned int DigitCount = strlen( Digits );
    unsigned int FirstLength = strlen( FirstKey );
    unsigned int SecondLength = strlen( SecondKey );

    if ( Out || Name ) {
        unsigned int i = 0;
        unsigned int j = 0;
        unsigned int Length = strlen( Name );

        for ( ; j < Length; j += 2 ) {
            Out[i] = ( FindNameDigit( Name[j] ) * DigitCount + FindNameDigit( Name[j + 1] ) )
                ^ SecondKey[i % SecondLength] ^ FirstKey[i % FirstLength];
            i++;
        }
        Out[i] = 0;
    }
    return Out;
}

// clGLIRCLib::GetName: the player's name as it was set.
char* clGLIRCLib::GetName( char* Out )
{
    UnscrambleName( Out, Style.Name );
    return Out;
}

static char HexText[IrcPacketSize];

// MakeHexText: the bytes for a line of the log, without leading zeros.
char* __stdcall MakeHexText( const unsigned char* Bytes, unsigned int Count )
{
    sprintf( HexText, "0x" );
    for ( unsigned int i = 0; i != Count; i++ ) {
        sprintf( HexText, "%s%X", HexText, Bytes[i] );
    }
    sprintf( HexText, "%s", HexText );
    return HexText;
}
