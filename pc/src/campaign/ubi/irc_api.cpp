// irc_api.cpp -- the game's calls into the chat client of the ubi.com library

#include "irc_client.h"

#include <string.h>

// All names are invented.

// OpenIrc: makes the chat client; its messages carry the name.
bool __stdcall OpenIrc( const char* Name )
{
    IrcClient = new clGLIRCLib;
    return IrcClient->Open( Name );
}

// UpdateIrc: works on what the server sent; the connection is over when that fails.
bool __stdcall UpdateIrc()
{
    if ( !IrcClient ) {
        return false;
    }
    if ( !IrcClient->Update() ) {
        IrcClient->Disconnect();
        return false;
    }
    return true;
}

// ConnectIrc
bool __stdcall ConnectIrc( const char* Host, unsigned short Port )
{
    if ( !IrcClient ) {
        return false;
    }
    return IrcClient->Connect( Host, Port );
}

// DisconnectIrc
bool __stdcall DisconnectIrc()
{
    if ( !IrcClient ) {
        return false;
    }
    return IrcClient->Disconnect();
}

// LoginIrc
bool __stdcall LoginIrc( const char* Nick, const char* Password, const char* RealName )
{
    if ( !IrcClient ) {
        return false;
    }
    return IrcClient->Login( 0, Nick, Password, RealName );
}

// QuitIrc
bool __stdcall QuitIrc( const char* Reason )
{
    if ( !IrcClient ) {
        return false;
    }

    IrcLine Line;

    if ( MakeIrcLine( Line, 1, Reason ) ) {
        IrcClient->SendLine( IrcCommandQuit, Line );
    }
    return IrcClient->Disconnect();
}

// JoinLobbyChat
bool __stdcall JoinLobbyChat( int GroupId, int LobbyId )
{
    if ( IrcClient ) {
        IrcLine Line;
        char Channel[IrcChannelSize];

        MakeLobbyChannel( Channel, LobbyId, GroupId );
        if ( MakeIrcLine( Line, 1, Channel ) ) {
            return IrcClient->SendLine( IrcCommandJoin, Line );
        }
    }
    return false;
}

// JoinPrivateChat: keeps the key for the next time.
bool __stdcall JoinPrivateChat( int GroupId, const char* Key )
{
    if ( IrcClient ) {
        IrcLine Line;
        char Channel[IrcChannelSize];
        char KeyText[IrcKeySize];

        MakePrivateChannel( Channel, GroupId );
        strcpy( KeyText, Key );
        IrcClient->AddKey( Channel, KeyText );
        if ( MakeIrcLine( Line, 2, Channel, KeyText ) ) {
            return IrcClient->SendLine( IrcCommandJoin, Line );
        }
    }
    return false;
}

// PartLobbyChat
bool __stdcall PartLobbyChat( int GroupId, int LobbyId, const char* Reason )
{
    if ( IrcClient ) {
        IrcLine Line;
        char Channel[IrcChannelSize];

        MakeLobbyChannel( Channel, LobbyId, GroupId );
        if ( MakeIrcLine( Line, 2, Channel, Reason ) ) {
            return IrcClient->SendLine( IrcCommandPart, Line );
        }
    }
    return false;
}

// PartPrivateChat: the reason does not go out.
bool __stdcall PartPrivateChat( int GroupId, const char* Reason )
{
    if ( IrcClient ) {
        IrcLine Line;
        char Channel[IrcChannelSize];

        MakePrivateChannel( Channel, GroupId );
        if ( MakeIrcLine( Line, 1, Channel ) ) {
            return IrcClient->SendLine( IrcCommandPart, Line );
        }
    }
    return false;
}

// SendLobbyMessage
bool __stdcall SendLobbyMessage( int GroupId, int LobbyId, const char* Text )
{
    if ( strlen( Text ) <= IrcMaxTextLength && IrcClient ) {
        IrcLine Line;
        char Channel[IrcChannelSize];
        char Out[IrcLineSize];

        if ( IrcClient->FormatText( Out, IrcLineSize, Text ) ) {
            MakeLobbyChannel( Channel, LobbyId, GroupId );
            if ( MakeIrcLine( Line, 2, Channel, Out ) ) {
                return IrcClient->SendLine( IrcCommandPrivmsg, Line );
            }
        }
    }
    return false;
}

// SendPrivateGroupMessage
bool __stdcall SendPrivateGroupMessage( int GroupId, const char* Text )
{
    if ( strlen( Text ) <= IrcMaxTextLength && IrcClient ) {
        IrcLine Line;
        char Channel[IrcChannelSize];
        char Out[IrcLineSize];

        if ( IrcClient->FormatText( Out, IrcLineSize, Text ) ) {
            MakePrivateChannel( Channel, GroupId );
            if ( MakeIrcLine( Line, 2, Channel, Out ) ) {
                return IrcClient->SendLine( IrcCommandPrivmsg, Line );
            }
        }
    }
    return false;
}

// SendPrivateMessage: to one player.
bool __stdcall SendPrivateMessage( const char* Nick, const char* Text )
{
    if ( strlen( Text ) <= IrcMaxTextLength && IrcClient ) {
        IrcLine Line;
        char Out[IrcLineSize];

        if ( IrcClient->FormatText( Out, IrcLineSize, Text )
            && MakeIrcLine( Line, 2, Nick, Out ) ) {
            return IrcClient->SendLine( IrcCommandPrivmsg, Line );
        }
    }
    return false;
}

// SendLobbyAction
bool __stdcall SendLobbyAction( int GroupId, int LobbyId, const char* Text )
{
    if ( strlen( Text ) <= IrcMaxTextLength && IrcClient ) {
        IrcLine Line;
        char Channel[IrcChannelSize];
        char Out[IrcLineSize];

        if ( IrcClient->FormatAction( Out, IrcLineSize, Text ) ) {
            MakeLobbyChannel( Channel, LobbyId, GroupId );
            if ( MakeIrcLine( Line, 2, Channel, Out ) ) {
                return IrcClient->SendLine( IrcCommandPrivmsg, Line );
            }
        }
    }
    return false;
}

// SendPrivateGroupAction
bool __stdcall SendPrivateGroupAction( int GroupId, const char* Text )
{
    if ( strlen( Text ) <= IrcMaxTextLength && IrcClient ) {
        IrcLine Line;
        char Channel[IrcChannelSize];
        char Out[IrcLineSize];

        if ( IrcClient->FormatAction( Out, IrcLineSize, Text ) ) {
            MakePrivateChannel( Channel, GroupId );
            if ( MakeIrcLine( Line, 2, Channel, Out ) ) {
                return IrcClient->SendLine( IrcCommandPrivmsg, Line );
            }
        }
    }
    return false;
}

// SendPrivateAction: to one player.
bool __stdcall SendPrivateAction( const char* Nick, const char* Text )
{
    if ( strlen( Text ) <= IrcMaxTextLength && IrcClient ) {
        IrcLine Line;
        char Out[IrcLineSize];

        if ( IrcClient->FormatAction( Out, IrcLineSize, Text )
            && MakeIrcLine( Line, 2, Nick, Out ) ) {
            return IrcClient->SendLine( IrcCommandPrivmsg, Line );
        }
    }
    return false;
}

// SilenceIrcPlayer: hides what a player says.
bool __stdcall SilenceIrcPlayer( const char* Nick )
{
    if ( IrcClient ) {
        IrcLine Line;
        char Mask[IrcLineSize];

        strcpy( Mask, "+" );
        strcat( Mask, Nick );
        strcat( Mask, "!*@*" );
        if ( MakeIrcLine( Line, 1, Mask ) ) {
            return IrcClient->SendLine( IrcCommandSilence, Line );
        }
    }
    return false;
}

// UnsilenceIrcPlayer: shows it again.
bool __stdcall UnsilenceIrcPlayer( const char* Nick )
{
    if ( IrcClient ) {
        IrcLine Line;
        char Mask[IrcLineSize];

        strcpy( Mask, "-" );
        strcat( Mask, Nick );
        strcat( Mask, "!*@*" );
        if ( MakeIrcLine( Line, 1, Mask ) ) {
            return IrcClient->SendLine( IrcCommandSilence, Line );
        }
    }
    return false;
}

// SetIrcAway
bool __stdcall SetIrcAway( const char* Text )
{
    if ( IrcClient ) {
        IrcLine Line;

        if ( MakeIrcLine( Line, 1, Text ) ) {
            return IrcClient->SendLine( IrcCommandAway, Line );
        }
    }
    return false;
}

// SetIrcBack
bool __stdcall SetIrcBack()
{
    if ( IrcClient ) {
        IrcLine Line;

        if ( MakeIrcLine( Line, 0 ) ) {
            return IrcClient->SendLine( IrcCommandAway, Line );
        }
    }
    return false;
}

// SetIrcOnError
void __stdcall SetIrcOnError( clGLIRCLib::TextCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnError = Callback;
    }
}

// SetIrcOnAnyLine
void __stdcall SetIrcOnAnyLine( clGLIRCLib::TextCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnAnyLine = Callback;
    }
}

// SetIrcOnUnknown
void __stdcall SetIrcOnUnknown( clGLIRCLib::TextCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnUnknown = Callback;
    }
}

// SetIrcOnWelcome
void __stdcall SetIrcOnWelcome( clGLIRCLib::EventCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnWelcome = Callback;
    }
}

// SetIrcOnNowAway
void __stdcall SetIrcOnNowAway( clGLIRCLib::EventCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnNowAway = Callback;
    }
}

// SetIrcOnBack
void __stdcall SetIrcOnBack( clGLIRCLib::EventCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnBack = Callback;
    }
}

// SetIrcOnQuit
void __stdcall SetIrcOnQuit( clGLIRCLib::ReplyCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnQuit = Callback;
    }
}

// SetIrcOnJoin
void __stdcall SetIrcOnJoin( clGLIRCLib::JoinCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnJoin = Callback;
    }
}

// SetIrcOnPart
void __stdcall SetIrcOnPart( clGLIRCLib::PartCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnPart = Callback;
    }
}

// SetIrcOnNames
void __stdcall SetIrcOnNames( clGLIRCLib::NamesCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnNames = Callback;
    }
}

// SetIrcOnGroupMessage
void __stdcall SetIrcOnGroupMessage( clGLIRCLib::GroupMessageCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnGroupMessage = Callback;
    }
}

// SetIrcOnPrivateMessage
void __stdcall SetIrcOnPrivateMessage( clGLIRCLib::PrivateMessageCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnPrivateMessage = Callback;
    }
}

// SetIrcOnGroupAction
void __stdcall SetIrcOnGroupAction( clGLIRCLib::GroupMessageCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnGroupAction = Callback;
    }
}

// SetIrcOnPrivateAction
void __stdcall SetIrcOnPrivateAction( clGLIRCLib::PrivateMessageCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnPrivateAction = Callback;
    }
}

// SetIrcOnAway
void __stdcall SetIrcOnAway( clGLIRCLib::ReplyCallback Callback )
{
    if ( IrcClient ) {
        IrcClient->OnAway = Callback;
    }
}

// SetIrcName
void __stdcall SetIrcName( const char* Name )
{
    if ( IrcClient ) {
        ScrambleName( IrcClient->Style.Name, Name );
    }
}

// SetIrcColor
void __stdcall SetIrcColor( int Value )
{
    if ( IrcClient ) {
        IrcClient->Style.Color = Value;
    }
}

// SetIrcTextSize
void __stdcall SetIrcTextSize( int Value )
{
    if ( IrcClient ) {
        IrcClient->Style.Size = Value;
    }
}

// SetIrcUnk28
void __stdcall SetIrcUnk28( int Value )
{
    if ( IrcClient ) {
        IrcClient->Style.unk_28 = Value;
    }
}

// SetIrcUnk2c
void __stdcall SetIrcUnk2c( int Value )
{
    if ( IrcClient ) {
        IrcClient->Style.unk_2c = Value;
    }
}

// SetIrcFont
void __stdcall SetIrcFont( const char* Font )
{
    if ( IrcClient ) {
        strcpy( IrcClient->Style.Font, Font );
    }
}

// GetIrcName
char* __stdcall GetIrcName( char* Out )
{
    return IrcClient->GetName( Out );
}

// GetIrcColor
int __stdcall GetIrcColor()
{
    return IrcClient->Style.Color;
}

// GetIrcTextSize
int __stdcall GetIrcTextSize()
{
    return IrcClient->Style.Size;
}

// GetIrcUnk28
int __stdcall GetIrcUnk28()
{
    return IrcClient->Style.unk_28;
}

// GetIrcUnk2c
int __stdcall GetIrcUnk2c()
{
    return IrcClient->Style.unk_2c;
}

// GetIrcFont
char* __stdcall GetIrcFont()
{
    return IrcClient->Style.Font;
}
