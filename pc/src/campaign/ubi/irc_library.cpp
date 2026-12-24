// irc_library.cpp -- the chat rooms of the ubi.com game service

#include "irc_client.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "empty_text.h"

// The class name comes from the type information of the image; the other names are invented.

#define CHAT_CHANNEL "#GrpChnId"
#define LOBBY_CHANNEL "#LobbyGrp"
#define PRIVATE_CHANNEL "#PrvGroup"
#define ACTION "ACTION"
#define STYLE_FORMAT "%[^%]%%%d%%%d%%%d%%%d%%%[^%]%%"

enum {
    ChannelPrefixLength = 9,
    StyleFields = 6,
    CallbackTextSize = 512,
    CtcpMark = 1                                // stands around a line that is no plain text
};

// clGLIRCLib::clGLIRCLib
clGLIRCLib::clGLIRCLib()
{
    int i;

    strcpy( Style.Name, GUbiEmptyText );
    Style.Color = 0xffffff;
    Style.Size = 9;
    Style.unk_28 = 0;
    Style.unk_2c = 0;
    strcpy( Style.Font, "Arial" );
    NameCount = 0;
    LobbyId = -1;
    GroupId = -1;
    bLobbyNames = false;
    bCollectingNames = false;
    for ( i = 0; i < IrcMaxNames; i++ ) {
        Names[i] = (char*)UbiAllocate( IrcNickSize + 1 );
        *Names[i] = 0;
    }
    strcpy( Keys, GUbiEmptyText );
    strcpy( Key, GUbiEmptyText );
    OnError = 0;
    OnUnknown = 0;
    OnAnyLine = 0;
    OnBack = 0;
    OnNowAway = 0;
    OnWelcome = 0;
    OnQuit = 0;
    OnJoin = 0;
    OnPart = 0;
    OnAway = 0;
    OnGroupMessage = 0;
    OnPrivateMessage = 0;
    OnGroupAction = 0;
    OnPrivateAction = 0;
    OnNames = 0;
    AnyLine = (Handler)&clGLIRCLib::HandleAnyLine;
    Replies[0] = (Handler)&clGLIRCLib::HandleUnknown;
    Replies[IrcFirstErrorReply] = (Handler)&clGLIRCLib::HandleUnknown;
    Commands[IrcCommandNone] = (Handler)&clGLIRCLib::HandleUnknown;
    Commands[IrcCommandPrivmsg] = (Handler)&clGLIRCLib::HandleMessage;
    Commands[IrcCommandJoin] = (Handler)&clGLIRCLib::HandleJoin;
    Commands[IrcCommandPart] = (Handler)&clGLIRCLib::HandlePart;
    Commands[IrcCommandQuit] = (Handler)&clGLIRCLib::HandleQuit;
    Commands[IrcCommandError] = (Handler)&clGLIRCLib::HandleError;
    Commands[IrcCommandAuth] = (Handler)&clGLIRCLib::HandleAuth;
    Replies[IrcReplyWelcome] = (Handler)&clGLIRCLib::HandleWelcome;
    Replies[IrcReplyNowAway] = (Handler)&clGLIRCLib::HandleNowAway;
    Replies[IrcReplyBack] = (Handler)&clGLIRCLib::HandleBack;
    Replies[IrcReplyAway] = (Handler)&clGLIRCLib::HandleAway;
    Replies[IrcReplyNames] = (Handler)&clGLIRCLib::HandleNames;
    Replies[IrcReplyEndOfNames] = (Handler)&clGLIRCLib::HandleEndOfNames;
}

// clGLIRCLib::~clGLIRCLib
clGLIRCLib::~clGLIRCLib()
{
    for ( int i = 0; i < IrcMaxNames; i++ ) {
        UbiRelease( Names[i] );
    }
}

// clGLIRCLib::Open
bool clGLIRCLib::Open( const char* Name )
{
    ScrambleName( Style.Name, Name );
    return clIRCEngine::Open();
}

// clGLIRCLib::FormatText: puts the player's name and style in front of a text.
bool clGLIRCLib::FormatText( char* Out, int Size, const char* Text )
{
    char Name[16];

    if ( _snprintf( Out, Size, "%s%%%d%%%d%%%d%%%d%%%s%%%s", UnscrambleName( Name, Style.Name ),
             Style.Color, Style.Size, Style.unk_28, Style.unk_2c, Style.Font, Text ) == -1 ) {
        *Out = 0;
        return false;
    }
    return true;
}

// clGLIRCLib::FormatAction: the same for something the player does.
bool clGLIRCLib::FormatAction( char* Out, int Size, const char* Text )
{
    char Name[16];

    if ( _snprintf( Out, Size, "\001%s %s%%%d%%%d%%%d%%%d%%%s%%%s\001", ACTION,
             UnscrambleName( Name, Style.Name ), Style.Color, Style.Size, Style.unk_28,
             Style.unk_2c, Style.Font, Text ) == -1 ) {
        *Out = 0;
        return false;
    }
    return true;
}

// clGLIRCLib::FormatRequest: a line that is no plain text and its name.
bool clGLIRCLib::FormatRequest( char* Out, int Size, const char* Name, const char* Text )
{
    if ( _snprintf( Out, Size, "\001%s %s\001", Name, Text ) == -1 ) {
        *Out = 0;
        return false;
    }
    return true;
}

// clGLIRCLib::HandleAnyLine: shows a whole line to the game.
void clGLIRCLib::HandleAnyLine( char* Prefix, char** Line )
{
    TextCallback Callback = OnAnyLine;

    if ( Callback ) {
        char Text[CallbackTextSize];

        strcpy( Text, Prefix );
        for ( int i = 0; Line[i]; i++ ) {
            strcat( Text, " " );
            strcat( Text, Line[i] );
        }
        Callback( Text );
    }
}

// clGLIRCLib::HandleUnknown: shows the parameters of a line nothing else takes.
void clGLIRCLib::HandleUnknown( char* Prefix, char** Parameters )
{
    TextCallback Callback = OnUnknown;

    if ( Callback ) {
        char Text[CallbackTextSize];

        for ( int i = 0; Parameters[i]; i++ ) {
            if ( i == 0 ) {
                strcpy( Text, Parameters[i] );
            } else {
                strcat( Text, " " );
                strcat( Text, Parameters[i] );
            }
        }
        Callback( Text );
    }
}

// clGLIRCLib::HandleMessage: a text or an action, for a room of the lobby or for this player.
void clGLIRCLib::HandleMessage( char* Prefix, char** Parameters )
{
    char* Target = Parameters[0];
    char* Text = Parameters[1];
    int Color;
    int Size;
    int Unk28;
    int Unk2c;
    char Name[16];
    char Font[132];
    char Body[IrcTextSize];

    if ( *Text == CtcpMark ) {
        Text++;

        char* End = strchr( Text, CtcpMark );

        if ( !End ) {
            return;
        }
        *End = 0;

        char* Rest = strchr( Text, ' ' );

        if ( !Rest ) {
            return;
        }
        *Rest = 0;
        Rest++;
        if ( strcmp( Text, ACTION ) == 0 ) {
            if ( sscanf( Rest, STYLE_FORMAT, Name, &Color, &Size, &Unk28, &Unk2c, Font )
                != StyleFields ) {
                return;
            }

            char* Part = strchr( Rest, '%' );

            for ( int i = 0; Part && i < StyleFields - 1; i++ ) {
                Part = strchr( Part + 1, '%' );
            }
            if ( !Part ) {
                return;
            }
            strcpy( Body, Part + 1 );
            if ( strcmp( Target, Nick ) == 0 ) {
                if ( OnPrivateAction ) {
                    OnPrivateAction( Prefix, Name, Body, Color, Size, Unk28, Unk2c, Font );
                }
            } else if ( strncmp( Target, LOBBY_CHANNEL, ChannelPrefixLength ) == 0 ) {
                int Group = -1;
                int Lobby = -1;

                sscanf( Target + ChannelPrefixLength, "%d.%d", &Lobby, &Group );
                if ( OnGroupAction ) {
                    OnGroupAction(
                        Prefix, Name, Lobby, Group, Body, Color, Size, Unk28, Unk2c, Font );
                }
            }
        }
    } else {
        if ( sscanf( Text, STYLE_FORMAT, Name, &Color, &Size, &Unk28, &Unk2c, Font )
            != StyleFields ) {
            return;
        }

        char* Part = strchr( Text, '%' );

        for ( int i = 0; Part && i < StyleFields - 1; i++ ) {
            Part = strchr( Part + 1, '%' );
        }
        if ( !Part ) {
            return;
        }
        strcpy( Body, Part + 1 );
        if ( strcmp( Target, Nick ) == 0 ) {
            if ( OnPrivateMessage ) {
                OnPrivateMessage( Prefix, Name, Body, Color, Size, Unk28, Unk2c, Font );
            }
        } else if ( strncmp( Target, LOBBY_CHANNEL, ChannelPrefixLength ) == 0 ) {
            int Group = -1;
            int Lobby = -1;

            sscanf( Target + ChannelPrefixLength, "%d.%d", &Lobby, &Group );
            if ( OnGroupMessage ) {
                OnGroupMessage(
                    Prefix, Name, Lobby, Group, Body, Color, Size, Unk28, Unk2c, Font );
            }
        }
    }
}

// clGLIRCLib::HandleWelcome: hides the player from the server's lists.
void clGLIRCLib::HandleWelcome( char* Prefix, char** Parameters )
{
    IrcLine Line;

    if ( MakeIrcLine( Line, 2, Nick, "+i" ) ) {
        SendLine( IrcCommandMode, Line );
    }
    if ( OnWelcome ) {
        OnWelcome();
    }
}

// clGLIRCLib::HandleNowAway
void clGLIRCLib::HandleNowAway( char* Prefix, char** Parameters )
{
    if ( OnNowAway ) {
        OnNowAway();
    }
}

// clGLIRCLib::HandleBack
void clGLIRCLib::HandleBack( char* Prefix, char** Parameters )
{
    if ( OnBack ) {
        OnBack();
    }
}

// clGLIRCLib::HandleJoin
void clGLIRCLib::HandleJoin( char* Prefix, char** Parameters )
{
    if ( Parameters[0]
        && strncmp( Parameters[0], LOBBY_CHANNEL, ChannelPrefixLength ) == 0 ) {
        int Group = -1;
        int Lobby = -1;

        sscanf( Parameters[0] + ChannelPrefixLength, "%d.%d", &Lobby, &Group );
        if ( OnJoin ) {
            OnJoin( Prefix, Lobby, Group );
        }
    }
}

// clGLIRCLib::HandlePart
void clGLIRCLib::HandlePart( char* Prefix, char** Parameters )
{
    if ( Parameters[0]
        && strncmp( Parameters[0], LOBBY_CHANNEL, ChannelPrefixLength ) == 0 ) {
        int Group = -1;
        int Lobby = -1;

        sscanf( Parameters[0] + ChannelPrefixLength, "%d.%d", &Lobby, &Group );
        if ( OnPart ) {
            OnPart( Prefix, Lobby, Group, Parameters[1] ? Parameters[1] : GUbiEmptyText );
        }
    }
}

// clGLIRCLib::HandleQuit
void clGLIRCLib::HandleQuit( char* Prefix, char** Parameters )
{
    if ( OnQuit && Parameters[0] ) {
        OnQuit( Prefix, Parameters[0] );
    }
}

// clGLIRCLib::HandleAway: the answer to a message for a player who is away.
void clGLIRCLib::HandleAway( char* Prefix, char** Parameters )
{
    if ( OnAway && Parameters[0] && Parameters[1] ) {
        OnAway( Parameters[0], Parameters[1] );
    }
}

// clGLIRCLib::HandleError
void clGLIRCLib::HandleError( char* Prefix, char** Parameters )
{
    if ( OnError && Parameters[0] ) {
        OnError( Parameters[0] );
    }
}

// clGLIRCLib::HandleNames: collects the names of a room and gives them to the game in lots.
void clGLIRCLib::HandleNames( char* Prefix, char** Parameters )
{
    int i;

    if ( !Parameters[1] || !Parameters[2] ) {
        return;
    }

    int Group = -1;
    int Lobby = -1;
    bool bLobby = false;

    if ( strncmp( Parameters[1], CHAT_CHANNEL, ChannelPrefixLength ) == 0 ) {
        Group = atol( Parameters[1] + ChannelPrefixLength );
    } else if ( strncmp( Parameters[1], LOBBY_CHANNEL, ChannelPrefixLength ) == 0 ) {
        sscanf( Parameters[1] + ChannelPrefixLength, "%d.%d", &Lobby, &Group );
        bLobby = true;
    } else if ( strncmp( Parameters[1], PRIVATE_CHANNEL, ChannelPrefixLength ) == 0 ) {
        Group = atol( Parameters[1] + ChannelPrefixLength );
    } else {
        return;
    }
    if ( !bCollectingNames && !bLobbyNames ) {
        bCollectingNames = true;
        GroupId = Group;
        bLobbyNames = bLobby;
        LobbyId = Lobby;
    } else if ( Group != GroupId || Lobby != LobbyId ) {
        if ( bLobbyNames && OnNames ) {
            OnNames( LobbyId, GroupId, Names, NameCount + 1 );
        }
        GroupId = Group;
        LobbyId = Lobby;
        bLobbyNames = bLobby;
        NameCount = 0;
        for ( i = 0; i < IrcMaxNames; i++ ) {
            *Names[i] = 0;
        }
    }

    char* Next;

    do {
        Next = strchr( Parameters[2], ' ' );
        if ( Next ) {
            *Next = 0;
            Next++;
        }
        if ( *Parameters[2] == '@' || *Parameters[2] == '+' || *Parameters[2] == '!' ) {
            Parameters[2]++;
        }
        strcpy( Names[NameCount], Parameters[2] );
        Parameters[2] = Next;
        NameCount++;
        Parameters[2] = Next;
    } while ( Next && NameCount < IrcMaxNames );
    if ( NameCount >= IrcMaxNames ) {
        if ( LobbyId && OnNames ) {
            OnNames( LobbyId, GroupId, Names, NameCount );
        }
        GroupId = Group;
        LobbyId = Lobby;
        bLobbyNames = bLobby;
        NameCount = 0;
        for ( i = 0; i < IrcMaxNames; i++ ) {
            *Names[i] = 0;
        }
        HandleNames( Prefix, Parameters );
    }
}

// clGLIRCLib::HandleEndOfNames: gives the game what is left.
void clGLIRCLib::HandleEndOfNames( char* Prefix, char** Parameters )
{
    if ( !Parameters[0] ) {
        return;
    }

    int Group = -1;
    int Lobby = -1;
    bool bLobby = false;

    if ( strncmp( Parameters[0], CHAT_CHANNEL, ChannelPrefixLength ) == 0 ) {
        Group = atol( Parameters[0] + ChannelPrefixLength );
    } else if ( strncmp( Parameters[0], LOBBY_CHANNEL, ChannelPrefixLength ) == 0 ) {
        sscanf( Parameters[0] + ChannelPrefixLength, "%d.%d", &Lobby, &Group );
        bLobby = true;
    } else if ( strncmp( Parameters[0], PRIVATE_CHANNEL, ChannelPrefixLength ) == 0 ) {
        Group = atol( Parameters[0] + ChannelPrefixLength );
    }
    if ( bCollectingNames ) {
        if ( bLobbyNames && OnNames ) {
            OnNames( LobbyId, GroupId, Names, NameCount );
        }
        RemoveKey( Parameters[0] );
    }
    if ( !bCollectingNames || GroupId != Group || bLobbyNames != bLobby
        || ( bLobbyNames && LobbyId != Lobby ) ) {
        if ( bLobby && OnNames ) {
            *Names[0] = 0;
            OnNames( Lobby, Group, Names, 0 );
        }
    }
    LobbyId = -1;
    GroupId = -1;
    bLobbyNames = false;
    bCollectingNames = false;
    NameCount = 0;
    for ( int i = 0; i < IrcMaxNames; i++ ) {
        *Names[i] = 0;
    }
}

// clGLIRCLib::HandleAuth: answers the server's number with the nick and the password.
void clGLIRCLib::HandleAuth( char* Prefix, char** Parameters )
{
    char Answer[256];
    IrcLine Line;

    MakeIrcAnswer( Answer, sizeof( Answer ), atol( Parameters[0] ), Nick, Password );
    if ( MakeIrcLine( Line, 1, Answer ) ) {
        SendLine( IrcCommandIam, Line );
    }
}

// clGLIRCLib::AddKey: nothing happens when there is no more room.
void clGLIRCLib::AddKey( const char* Channel, const char* Key )
{
    if ( sizeof( Keys ) - 1 - strlen( Keys ) >= strlen( Channel ) + strlen( Key ) + 1 ) {
        strcat( Keys, Channel );
        strcat( Keys, ":" );
        strcat( Keys, Key );
    }
}

// clGLIRCLib::FindKey: the key of a channel, or an empty text.
char* clGLIRCLib::FindKey( const char* Channel )
{
    char* Found = strstr( Keys, Channel );

    if ( !Found ) {
        return GUbiEmptyText;
    }
    Found = strchr( Found, ':' );
    if ( !Found ) {
        return GUbiEmptyText;
    }
    strncpy( Key, Found + 1, IrcKeySize );

    char* End = strchr( Key, '#' );

    if ( End ) {
        *End = 0;
    }
    return Key;
}

// clGLIRCLib::RemoveKey: takes a channel and its key out.
void clGLIRCLib::RemoveKey( const char* Channel )
{
    char* Found = strstr( Keys, Channel );

    if ( Found ) {
        *Found = 0;
        Found++;
        Found = strchr( Found, '#' );
        if ( Found ) {
            strcat( Keys, Found );
        }
    }
}
