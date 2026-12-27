// irc_engine.cpp -- the connection of the ubi.com library to a chat server

#include "debug_print.h"
#include "irc_client.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "crypto_calls.h"
#include "empty_text.h"

// The class name comes from the type information of the image; the other names are invented.

enum { ConnectRetrySeconds = 20, ReceiveTimeout = 120 };

// The key both ends know.
static unsigned char IrcCipherKey[16] = {
    0x06, 0xe2, 0xc8, 0x46, 0x01, 0x90, 0x55, 0x7c, 0x3c, 0xa1, 0xcd, 0xa3, 0xe3, 0xa1, 0x10, 0x6c
};

static char IrcNoPrefix[4];

// clIRCEngine::clIRCEngine
clIRCEngine::clIRCEngine()
{
    int i;

    Cipher = UbiCrypto::CreateCipher(
        CryptoAlgorithm::Blowfish, IrcCipherKey, sizeof( IrcCipherKey ) );
    strcpy( Nick, GUbiEmptyText );
    strcpy( Host, GUbiEmptyText );
    ConnectTime = 0;
    Port = 0;
    for ( i = 0; i < IrcMaxCommands; i++ ) {
        Commands[i] = 0;
    }
    for ( i = 0; i < IrcMaxReplies; i++ ) {
        Replies[i] = 0;
    }
}

// clIRCEngine::~clIRCEngine
clIRCEngine::~clIRCEngine()
{
    UbiCrypto::DestroyCipher( Cipher );
}

// clIRCEngine::Open
bool clIRCEngine::Open()
{
    SetTimeout( ReceiveTimeout );
    return true;
}

// clIRCEngine::SetCommandHandler
bool clIRCEngine::SetCommandHandler( short Command, Handler InHandler )
{
    Commands[Command] = InHandler;
    return true;
}

// clIRCEngine::SetReplyHandler
bool clIRCEngine::SetReplyHandler( short Reply, Handler InHandler )
{
    Replies[Reply] = InHandler;
    return true;
}

// clIRCEngine::SendLine: sends one line enciphered behind its size.
bool clIRCEngine::SendLine( short Command, char** Line )
{
    char Text[IrcLineSize];
    unsigned int Size;
    unsigned char Packet[IrcPacketSize];

    if ( !bConnected ) {
        return false;
    }
    if ( !FormatIrcLine( Text, Command, Line ) ) {
        return false;
    }
    Size = IrcPacketSize - sizeof( unsigned short );
    if ( !UbiCrypto::Encrypt( Cipher, (unsigned char*)Text, strlen( Text ),
             Packet + sizeof( unsigned short ), &Size ) ) {
        return false;
    }
    *(unsigned short*)Packet = htons( Size );
    return SendNow( (char*)Packet, Size + sizeof( unsigned short ) ) ? true : false;
}

// clIRCEngine::Dispatch: gives a line of the server to whoever wants it.
bool clIRCEngine::Dispatch( char* Prefix, char* Command, char** Parameters )
{
    if ( Prefix && *Prefix ) {
        char* End = strchr( Prefix, '!' );

        if ( End ) {
            *End = 0;
        } else {
            *Prefix = 0;
        }
    }
    if ( AnyLine ) {
        char* Line[IrcMaxParameters + 2];

        Line[0] = Command;
        memcpy( &Line[1], Parameters, sizeof( IrcLine ) );
        ( this->*AnyLine )( Prefix, Line );
    }

    int Reply = atol( Command );

    if ( Reply ) {
        // The first parameter of a reply is the player's own nick.
        if ( Replies[Reply] ) {
            ( this->*Replies[Reply] )( Prefix, Parameters + 1 );
        } else if ( Reply < IrcFirstErrorReply ) {
            if ( Replies[0] ) {
                ( this->*Replies[0] )( Prefix, Parameters + 1 );
            } else if ( Replies[IrcFirstErrorReply] ) {
                ( this->*Replies[IrcFirstErrorReply] )( Prefix, Parameters + 1 );
            }
        }
    } else {
        int Number = FindIrcCommand( Command );

        switch ( Number ) {
            default:
                if ( Commands[Number] ) {
                    ( this->*Commands[Number] )( Prefix, Parameters );
                } else if ( Commands[IrcCommandNone] ) {
                    ( this->*Commands[IrcCommandNone] )( Prefix, Parameters );
                }
                break;
            case IrcCommandPing: {
                IrcLine Line;

                if ( MakeIrcLine( Line, 1, Parameters[0] ) ) {
                    SendLine( IrcCommandPong, Line );
                }
                break;
            }
            case IrcCommandNick:
                if ( strcmp( Prefix, Nick ) == 0 ) {
                    strcpy( Nick, Parameters[0] );
                }
                break;
        }
    }
    return true;
}

// clIRCEngine::ParseLine: takes a line apart where it stands.
bool clIRCEngine::ParseLine( char* Line )
{
    char* Prefix;
    char* Rest;
    char* Parameters[IrcMaxParameters + 1];
    int Count = 0;

    while ( *Line == ' ' ) {
        Line++;
    }
    if ( *Line != ':' ) {
        Prefix = IrcNoPrefix;
    } else {
        Prefix = Line + 1;
        Line = strchr( Line, ' ' );
        if ( !Line ) {
            return false;
        }
        *Line = 0;
        Line++;
    }
    while ( *Line == ' ' ) {
        Line++;
    }
    if ( !*Line ) {
        UbiDebugPrint( "Empty message from %s\n", Prefix );
        return true;
    }
    Rest = strchr( Line, ' ' );
    if ( Rest ) {
        *Rest = 0;
        Rest++;
    }
    if ( Rest ) {
        for ( Count = 0; Count < IrcMaxParameters; ) {
            while ( *Rest == ' ' ) {
                *Rest = 0;
                Rest++;
            }
            if ( !*Rest ) {
                break;
            }
            if ( *Rest == ':' ) {
                Rest++;
                Parameters[Count++] = Rest;
                break;
            }
            Parameters[Count++] = Rest;
            Rest = strchr( Rest, ' ' );
            if ( !Rest ) {
                break;
            }
            *Rest = 0;
            Rest++;
        }
    }
    for ( ; Count < IrcMaxParameters + 1; Count++ ) {
        Parameters[Count] = 0;
    }
    return Dispatch( Prefix, Line, Parameters );
}

// clIRCEngine::Update: works on every complete packet that has arrived.
bool clIRCEngine::Update()
{
    char Packet[IrcPacketSize];
    char Text[IrcPacketSize];
    unsigned int TextSize;

    if ( !bConnected ) {
        return false;
    }
    if ( !Receive() ) {
        return false;
    }

    unsigned int Left = Received.Used;

    while ( Left > sizeof( unsigned short ) ) {
        TextSize = IrcPacketSize;
        if ( !Received.Peek( sizeof( unsigned short ), Packet ) ) {
            return false;
        }

        unsigned short Size = ntohs( *(unsigned short*)Packet );

        if ( Left - sizeof( unsigned short ) < Size ) {
            break;
        }
        if ( !Received.Read( Size + sizeof( unsigned short ), Packet ) ) {
            return false;
        }
        Left -= Size + sizeof( unsigned short );
        if ( !UbiCrypto::Decrypt( Cipher, (unsigned char*)Packet + sizeof( unsigned short ), Size,
                 (unsigned char*)Text, &TextSize ) ) {
            return false;
        }

        char* Line = Text;
        char* End = strstr( Line, "\r\n" );

        while ( End ) {
            *End = 0;
            ParseLine( Line );
            Line = End + 2;
            End = strstr( Line, "\r\n" );
        }
    }
    return true;
}

// clIRCEngine::Connect: does not try the same server again at once.
bool clIRCEngine::Connect( const char* InHost, unsigned short InPort )
{
    if ( strcmp( Host, InHost ) == 0 && Port == InPort ) {
        if ( bConnected ) {
            return true;
        }
        if ( time( 0 ) < ConnectTime + ConnectRetrySeconds ) {
            return false;
        }
    } else if ( bConnected ) {
        Disconnect();
    }
    if ( !clTCPProtocol::Connect( InHost, InPort ) ) {
        return false;
    }
    SetTimeout( 0 );
    ConnectTime = time( 0 );
    strcpy( Host, InHost );
    Port = InPort;
    return true;
}

// clIRCEngine::Disconnect
bool clIRCEngine::Disconnect()
{
    if ( bConnected ) {
        Close();
    }
    return true;
}

// clIRCEngine::Login
bool clIRCEngine::Login( const char* ServerPassword, const char* InNick, const char* InPassword,
    const char* RealName )
{
    IrcLine Line;
    bool bSent = true;

    if ( ServerPassword && *ServerPassword ) {
        if ( !MakeIrcLine( Line, 1, ServerPassword ) ) {
            return false;
        }
        bSent |= SendLine( IrcCommandPass, Line );
    }
    if ( !InNick || !*InNick || !InPassword || !*InPassword ) {
        return false;
    }
    if ( !MakeIrcLine( Line, 1, InNick ) ) {
        return false;
    }
    bSent |= SendLine( IrcCommandNick, Line );
    if ( !MakeIrcLine( Line, 4, InPassword, "+i", "0", RealName ) ) {
        return false;
    }
    bSent |= SendLine( IrcCommandUser, Line );
    strcpy( Nick, InNick );
    strcpy( Password, InPassword );
    return bSent;
}
