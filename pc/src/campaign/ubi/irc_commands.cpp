// irc_commands.cpp -- the commands of the chat protocol and the lines they make

#include "irc_client.h"

#include <stdarg.h>
#include <string.h>

// All names are invented; the texts of the commands are the program's own.

// FindIrcCommand: the number of a command a server may send.
int __stdcall FindIrcCommand( const char* Name )
{
    switch ( *Name ) {
        case 0:
            return IrcCommandNone;
        case 'A':
            if ( strcmp( Name, "AUTH" ) == 0 ) {
                return IrcCommandAuth;
            }
            return strcmp( Name, "AWAY" ) == 0 ? IrcCommandAway : IrcCommandNone;
        case 'E':
            return strcmp( Name, "ERROR" ) == 0 ? IrcCommandError : IrcCommandNone;
        case 'I':
            if ( strcmp( Name, "INVITE" ) == 0 ) {
                return IrcCommandInvite;
            }
            return strcmp( Name, "IAM" ) == 0 ? IrcCommandIam : IrcCommandNone;
        case 'J':
            return strcmp( Name, "JOIN" ) == 0 ? IrcCommandJoin : IrcCommandNone;
        case 'K':
            if ( strcmp( Name, "KICK" ) == 0 ) {
                return IrcCommandKick;
            }
            return strcmp( Name, "KILL" ) == 0 ? IrcCommandKill : IrcCommandNone;
        case 'M':
            return strcmp( Name, "MODE" ) == 0 ? IrcCommandMode : IrcCommandNone;
        case 'N':
            if ( strcmp( Name, "NICK" ) == 0 ) {
                return IrcCommandNick;
            }
            return strcmp( Name, "NOTICE" ) == 0 ? IrcCommandNotice : IrcCommandNone;
        case 'P':
            if ( strcmp( Name, "PART" ) == 0 ) {
                return IrcCommandPart;
            }
            if ( strcmp( Name, "PING" ) == 0 ) {
                return IrcCommandPing;
            }
            if ( strcmp( Name, "PONG" ) == 0 ) {
                return IrcCommandPong;
            }
            return strcmp( Name, "PRIVMSG" ) == 0 ? IrcCommandPrivmsg : IrcCommandNone;
        case 'Q':
            return strcmp( Name, "QUIT" ) == 0 ? IrcCommandQuit : IrcCommandNone;
        case 'S':
            return strcmp( Name, "SILENCE" ) == 0 ? IrcCommandSilence : IrcCommandNone;
        case 'T':
            return strcmp( Name, "TOPIC" ) == 0 ? IrcCommandTopic : IrcCommandNone;
        case 'W':
            return strcmp( Name, "WALLOPS" ) == 0 ? IrcCommandWallops : IrcCommandNone;
    }
    return IrcCommandNone;
}

// GetIrcCommandName
const char* __stdcall GetIrcCommandName( short Command )
{
    switch ( Command ) {
        case IrcCommandAway:
            return "AWAY";
        case IrcCommandError:
            return "ERROR";
        case IrcCommandNick:
            return "NICK";
        case IrcCommandOper:
            return "OPER";
        case IrcCommandPass:
            return "PASS";
        case IrcCommandQuit:
            return "QUIT";
        case IrcCommandSquit:
            return "SQUIT";
        case IrcCommandUser:
            return "USER";
        case IrcCommandInvite:
            return "INVITE";
        case IrcCommandJoin:
            return "JOIN";
        case IrcCommandKick:
            return "KICK";
        case IrcCommandList:
            return "LIST";
        case IrcCommandMode:
            return "MODE";
        case IrcCommandName:
            return "NAME";
        case IrcCommandPart:
            return "PART";
        case IrcCommandTopic:
            return "TOPIC";
        case IrcCommandAdmin:
            return "ADMIN";
        case IrcCommandDns:
            return "DNS";
        case IrcCommandHash:
            return "HASH";
        case IrcCommandHelp:
            return "HELP";
        case IrcCommandInfo:
            return "INFO";
        case IrcCommandMotd:
            return "MOTD";
        case IrcCommandLinks:
            return "LINKS";
        case IrcCommandLusers:
            return "LUSERS";
        case IrcCommandMap:
            return "MAP";
        case IrcCommandStats:
            return "STATS";
        case IrcCommandTime:
            return "TIME";
        case IrcCommandTrace:
            return "TRACE";
        case IrcCommandVersion:
            return "VERSION";
        case IrcCommandClose:                   // has no text of its own
        case IrcCommandConnect:
            return "CONNECT";
        case IrcCommandDie:
            return "DIE";
        case IrcCommandGline:
            return "GLINE";
        case IrcCommandKill:
            return "KILL";
        case IrcCommandRehash:
            return "REHASH";
        case IrcCommandRestart:
            return "RESTART";
        case IrcCommandSettime:
            return "SETTIME";
        case IrcCommandCnotice:
            return "CNOTICE";
        case IrcCommandCprivmsg:
            return "CPRIVMSG";
        case IrcCommandNotice:
            return "NOTICE";
        case IrcCommandPrivmsg:
            return "PRIVMSG";
        case IrcCommandSilence:
            return "SILENCE";
        case IrcCommandWallchops:
            return "WALLCHOPS";
        case IrcCommandWallops:
            return "WALLOPS";
        case IrcCommandIson:
            return "ISON";
        case IrcCommandUserhost:
            return "USERHOST";
        case IrcCommandUserip:
            return "USERIP";
        case IrcCommandWho:
            return "WHO";
        case IrcCommandWhois:
            return "WHOIS";
        case IrcCommandWhowas:
            return "WHOWAS";
        case IrcCommandPing:
            return "PING";
        case IrcCommandPong:
            return "PONG";
        case IrcCommandRping:
            return "RPING";
        case IrcCommandUping:
            return "UPING";
        case IrcCommandAuth:
            return "AUTH";
        case IrcCommandIam:
            return "IAM";
    }
    return 0;
}

// FormatIrcLine: the command and its parameters; the last one may hold blanks.
bool __stdcall FormatIrcLine( char* Out, short Command, char** Line )
{
    int i;

    Line[0] = (char*)GetIrcCommandName( Command );
    if ( !Line[0] ) {
        return false;
    }

    int Length = 0;
    int Index = 0;

    while ( Index < IrcMaxParameters && Line[Index + 1] ) {
        int Size = strlen( Line[Index] );

        for ( i = 0; i < Size && Length < IrcTextSize - 2; i++ ) {
            Out[Length++] = Line[Index][i];
        }
        if ( Length >= IrcTextSize - 2 ) {
            return false;
        }
        Out[Length++] = ' ';
        Index++;
    }
    if ( Length >= IrcTextSize - 2 ) {
        return false;
    }
    if ( Index ) {
        Out[Length++] = ':';
    }

    int Size = strlen( Line[Index] );

    for ( i = 0; i < Size && Length < IrcTextSize - 2; i++ ) {
        Out[Length++] = Line[Index][i];
    }
    Out[Length++] = '\r';
    Out[Length++] = '\n';
    Out[Length] = 0;
    return true;
}

// MakeIrcLine: puts the parameters into their places; the command goes into the first one later.
bool __cdecl MakeIrcLine( char** Line, int Count, ... )
{
    va_list Arguments;

    if ( Count > IrcMaxParameters ) {
        return false;
    }
    va_start( Arguments, Count );
    for ( int i = 0; i < Count; i++ ) {
        Line[i + 1] = va_arg( Arguments, char* );
    }
    va_end( Arguments );
    Line[Count + 1] = 0;
    return true;
}
