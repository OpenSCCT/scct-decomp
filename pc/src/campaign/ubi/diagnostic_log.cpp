// diagnostic_log.cpp -- the log file of the ubi.com online library

#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "cl_message.h"
#include "diagnostic_log.h"
#include "tree_rebalance.h"
#include "empty_text.h"
#include "event_name.h"
#include <stdio.h>
#include "diagnostic_text.h"

enum {
    KeptFiles = 5,
    RotationSeconds = 12 * 60 * 60
};

// The kinds of message told apart here, after the names AppendMessageName prints. guess: 209
// carries the messages of the lobby server.
enum {
    MessageSuccess = 38,
    MessageFail = 39,
    MessageLobby = 209
};

// The senders of a message to the services.
enum {
    SenderRouter = 1,
    SenderArena,
    SenderWaitModule,
    SenderPlayer,
    SenderAllPlayers,
    SenderDatabase,
    SenderPlayerList,
    SenderGame = 9,
    SenderAdmin,
    SenderLobby = 12
};

// DiagnosticLog::DiagnosticLog: a log in a file. A level that is not above zero asks for the
// console as well.
DiagnosticLog::DiagnosticLog( const char* InFileName, int InLevel, unsigned char InMode )
{
    NextRotation = time( 0 ) + RotationSeconds;
    strcpy( FileName, InFileName ? InFileName : GUbiEmptyText );
    Mode = InMode;
    File = 0;
    if ( InFileName != 0 ) {
        Open( InMode );
    }
    if ( InLevel <= 0 ) {
        InLevel = -InLevel;
        bPrint = true;
    } else {
        bPrint = false;
    }
    Level = InLevel;
}

// DiagnosticLog::DiagnosticLog: the same for the categories in a list with commas.
DiagnosticLog::DiagnosticLog( const char* InFileName, int InLevel, unsigned char InMode,
    const char* CategoryList )
{
    char Categories[1024];
    char* Category;

    NextRotation = time( 0 ) + RotationSeconds;
    strcpy( FileName, InFileName ? InFileName : GUbiEmptyText );
    Mode = InMode;
    File = 0;
    Open( InMode );
    if ( InLevel <= 0 ) {
        InLevel = -InLevel;
        bPrint = true;
    } else {
        bPrint = false;
    }
    Level = InLevel;
    strcpy( Categories, CategoryList );
    for ( Category = strtok( Categories, "," ); Category != 0; Category = strtok( 0, "," ) ) {
        this->Categories.insert( atol( Category ) );
    }
}

// DiagnosticLog::~DiagnosticLog
DiagnosticLog::~DiagnosticLog()
{
    if ( File != 0 ) {
        fclose( File );
        File = 0;
    }
}

// DiagnosticLog::WriteMessage: writes a message, if its level and its category are logged.
bool DiagnosticLog::WriteMessage( int InLevel, const char* Module, const char* DefaultModule,
    const char* Source, clMessage* Message )
{
    DiagnosticText Text;

    if ( InLevel < Level ) {
        return false;
    }
    if ( !IsLogged( Message->Type ) ) {
        return true;
    }
    if ( Message->Type == MessageLobby && Message->MessageKind == clMessage::Service ) {
        unsigned short LobbyType;

        if ( !( (clGSMessage*)Message )->Data->GetNumber( &LobbyType, 0 ) ) {
            clDataList* List;

            if ( !( (clGSMessage*)Message )->Data->GetList( &List, 1 ) ) {
                return false;
            }
            List->GetNumber( &LobbyType, 0 );
        }
        if ( !IsLogged( LobbyType ) ) {
            return true;
        }
    }

    char Time[128];

    if ( *Module == 0 ) {
        Module = DefaultModule;
    }
    Text << FormatTime( Time ) << " [" << Source << "] [" << Module << "] ";

    clGSMessage* GSMessage = dynamic_cast<clGSMessage*>( Message );

    if ( GSMessage != 0 ) {
        AppendMessage( Text, Message->Type, GSMessage->Data );
    } else {
        Message->Format( Text );
    }
    Rotate();
    if ( File != 0 ) {
        if ( fprintf( File, "%s", Text.c_str() ) == 0 ) {
            Open( AppendToFile );
        } else {
            fflush( File );
        }
    }
    if ( IsPrinted() ) {
        printf( "%s", Text.c_str() );
    }
    return true;
}

// DiagnosticLog::Write: writes one line, if it is important enough, to the file and the console.
bool DiagnosticLog::Write( int InLevel, const char* Module, const char* DefaultModule,
    const char* Source, const char* Text )
{
    DiagnosticText Line;
    char Time[128];

    if ( InLevel < Level ) {
        return false;
    }
    if ( *Module == 0 ) {
        Module = DefaultModule;
    }
    Line << FormatTime( Time ) << " " << "[" << Source << "] [" << Module << "] [" << Text << "]\n";
    Rotate();
    if ( File ) {
        if ( fprintf( File, "%s", Line.c_str() ) == 0 ) {
            Open( AppendToFile );
        } else {
            fflush( File );
        }
    }
    if ( IsPrinted() ) {
        printf( "%s", Line.c_str() );
    }
    return true;
}

// DiagnosticLog::FormatTime: writes the date and time of day in Greenwich.
char* DiagnosticLog::FormatTime( char* Text )
{
    time_t Now = time( 0 );
    struct tm* Date = gmtime( &Now );

    sprintf( Text, "[%.2d/%.2d/%.2d, %.2d:%.2d:%.2d]", Date->tm_mday, Date->tm_mon + 1,
        Date->tm_year + 1900, Date->tm_hour, Date->tm_min, Date->tm_sec );
    return Text;
}

// DiagnosticLog::IsLogged: every category is logged when none was asked for.
bool DiagnosticLog::IsLogged( int Category )
{
    if ( Categories.size() == 0 ) {
        return true;
    }
    if ( Categories.find( Category ) != Categories.end() ) {
        return true;
    }
    return false;
}

// DiagnosticLog::Open: opens the file to add to it or to begin it anew.
void DiagnosticLog::Open( unsigned char Mode )
{
    if ( File ) {
        fclose( File );
        File = 0;
    }
    if ( strcmp( FileName, EmptyFileName ) != 0 ) {
        switch ( Mode ) {
        case AppendToFile:
            File = fopen( FileName, "a" );
            break;
        case BeginFile:
            File = fopen( FileName, "w" );
            break;
        }
    }
}

// DiagnosticLog::Rotate: twice a day keeps the file under a number and begins a new one.
void DiagnosticLog::Rotate()
{
    if ( (unsigned int)time( 0 ) > NextRotation ) {
        if ( strcmp( FileName, EmptyFileName ) != 0 ) {
            char From[256];
            char Oldest[256];
            char To[256];

            if ( File ) {
                fclose( File );
                File = 0;
            }
            sprintf( Oldest, "%s.%i", FileName, KeptFiles );
            remove( Oldest );
            for ( int Index = KeptFiles - 1; Index >= 0; --Index ) {
                sprintf( To, "%s.%i", FileName, Index + 1 );
                if ( Index == 0 ) {
                    if ( File ) {
                        fclose( File );
                    }
                    strncpy( From, FileName, sizeof( From ) );
                    if ( From[sizeof( From ) - 1] ) {
                        From[sizeof( From ) - 1] = 0;
                    }
                } else {
                    sprintf( From, "%s.%i", FileName, Index );
                }
                rename( From, To );
            }
        }
        Open( AppendToFile );
        NextRotation = time( 0 ) + RotationSeconds;
    }
}

// DiagnosticLog::AppendMessage: writes a message's kind and content. An answer names the kind it
// answers. A lobby message has a kind of its own inside.
void DiagnosticLog::AppendMessage( DiagnosticText& Text, unsigned char Message, clDataList* Data )
{
    clDataList* Content;
    unsigned short ShortKind; // a message's kind read as a short: the answered or the lobby one
    unsigned char Answered;
    int Kind;

    Text << "[";
    AppendMessageName( Message, Text );
    Text << "] ";
    switch ( Message ) {
    case MessageSuccess:
    case MessageFail:
        if ( !Data->GetBytes( &Answered, 1, 0 ) ) {
            Data->GetNumber( &ShortKind, 0 );
            Answered = (unsigned char)ShortKind;
        }
        Text << "[ ";
        AppendMessageName( Answered, Text );
        Text << " ";
        if ( Data->GetList( &Content, 1 ) ) {
            Content->AppendText( Text );
        }
        Text << "]\n";
        break;
    case MessageLobby:
        Data->GetNumber( &ShortKind, 0 );
        if ( ShortKind == 0 ) {
            clDataStr Name;
            clDataList* Inner;

            Data->GetText( &Name, 0 );
            Data->GetList( &Inner, 1 );
            Inner->GetNumber( &ShortKind, 0 );
            Inner->GetList( &Content, 1 );
            Text << "[\"" << Name << "\" ";
        } else if ( !Data->GetList( &Content, 1 ) ) {
            Content = new clDataList;
            Data->push_back( Content );
        }
        Text << "[ ";
        AppendLobbyName( ShortKind, Text );
        Text << ' ';
        Kind = ShortKind;
        if ( Kind >= MessageSuccess && Kind <= MessageFail ) {
            unsigned short LobbyAnswered;
            clDataList* Reason;

            Content->GetNumber( &LobbyAnswered, 0 );
            Text << "[ ";
            AppendLobbyName( LobbyAnswered, Text );
            Text << " ";
            if ( Content->GetList( &Reason, 1 ) ) {
                Reason->AppendText( Text );
            }
        } else {
            Content->AppendText( Text );
        }
        Text << "]\n";
        break;
    default:
        Data->AppendText( Text );
        Text << '\n';
        break;
    }
}

#define MESSAGE_NAME(Id, Name) case Id: Text << #Name; break

void DiagnosticLog::AppendMessageName(unsigned char Message, DiagnosticText& Text)
{
    switch (Message) {
    MESSAGE_NAME(58, STILLALIVE);
    MESSAGE_NAME(55, KILLMODULE);
    MESSAGE_NAME(38, GSSUCCESS);
    MESSAGE_NAME(39, GSFAIL);
    MESSAGE_NAME(1, NEWUSERREQUEST);
    MESSAGE_NAME(2, CONNECTIONREQUEST);
    MESSAGE_NAME(3, PLAYERNEW);
    MESSAGE_NAME(4, DISCONNECTION);
    MESSAGE_NAME(5, PLAYERREMOVED);
    MESSAGE_NAME(7, NEWS);
    MESSAGE_NAME(8, SEARCHPLAYER);
    MESSAGE_NAME(9, REMOVEACCOUNT);
    MESSAGE_NAME(11, SERVERSLIST);
    MESSAGE_NAME(127, ROUTEURLIST);
    MESSAGE_NAME(19, PLAYERINFO);
    MESSAGE_NAME(13, SESSIONLIST);
    MESSAGE_NAME(15, PLAYERLIST);
    MESSAGE_NAME(220, ROUTERGLOBALSTATS);
    MESSAGE_NAME(54, NEWWAITMODULE);
    MESSAGE_NAME(24, CHAT);
    MESSAGE_NAME(20, CHATALL);
    MESSAGE_NAME(22, CHATSESSION);
    MESSAGE_NAME(21, CHATLIST);
    MESSAGE_NAME(26, CREATESESSION);
    MESSAGE_NAME(27, SESSIONNEW);
    MESSAGE_NAME(28, JOINSESSION);
    MESSAGE_NAME(31, JOINNEW);
    MESSAGE_NAME(32, LEAVESESSION);
    MESSAGE_NAME(33, JOINLEAVE);
    MESSAGE_NAME(34, SESSIONREMOVE);
    MESSAGE_NAME(59, PING);
    MESSAGE_NAME(45, UPDATEPLAYERINFO);
    MESSAGE_NAME(16, GETGROUPINFO);
    MESSAGE_NAME(17, GROUPINFO);
    MESSAGE_NAME(18, GETPLAYERINFO);
    MESSAGE_NAME(97, ADVERTISEMENT);
    MESSAGE_NAME(98, MODIFYUSER);
    MESSAGE_NAME(99, STARTGAME);
    MESSAGE_NAME(40, BEGINGAME);
    MESSAGE_NAME(205, BEGINCLIENTHOSTGAME);
    MESSAGE_NAME(100, CHANGEVERSION);
    MESSAGE_NAME(101, PAGER);
    MESSAGE_NAME(102, LOGIN);
    MESSAGE_NAME(103, PHOTO);
    MESSAGE_NAME(104, LOGINARENA);
    MESSAGE_NAME(48, MASTERCHANGED);
    MESSAGE_NAME(51, UPDATESESSIONSTATE);
    MESSAGE_NAME(148, GROUPDATA);
    MESSAGE_NAME(203, DEFERREDGAMESTARTED);
    MESSAGE_NAME(106, SQLCREATE);
    MESSAGE_NAME(108, SQLDELETE);
    MESSAGE_NAME(107, SQLSELECT);
    MESSAGE_NAME(109, SQLSET);
    MESSAGE_NAME(110, SQLSTAT);
    MESSAGE_NAME(111, SQLQUERY);
    MESSAGE_NAME(60, PLAYERKICK);
    MESSAGE_NAME(61, PLAYERMUTE);
    MESSAGE_NAME(62, ALLOWGAME);
    MESSAGE_NAME(63, FORBIDGAME);
    MESSAGE_NAME(64, GAMELIST);
    MESSAGE_NAME(65, UPDATEADVERTISMEMENTS);
    MESSAGE_NAME(66, UPDATENEWS);
    MESSAGE_NAME(67, VERSIONLIST);
    MESSAGE_NAME(70, UPDATEDISTANTROUTERS);
    MESSAGE_NAME(68, UPDATEVERSIONS);
    MESSAGE_NAME(72, STAT_PLAYER);
    MESSAGE_NAME(73, STAT_GAME);
    MESSAGE_NAME(52, URGENTMESSAGE);
    MESSAGE_NAME(74, UPDATEFRIEND);
    MESSAGE_NAME(75, ADDFRIEND);
    MESSAGE_NAME(76, DELFRIEND);
    MESSAGE_NAME(77, LOGINWAITMODULE);
    MESSAGE_NAME(78, LOGINFRIENDS);
    MESSAGE_NAME(79, ADDIGNOREFRIEND);
    MESSAGE_NAME(80, DELIGNOREFRIEND);
    MESSAGE_NAME(81, STATUSCHANGE);
    MESSAGE_NAME(82, JOINARENA);
    MESSAGE_NAME(83, LEAVEARENA);
    MESSAGE_NAME(84, IGNORELIST);
    MESSAGE_NAME(85, IGNOREFRIEND);
    MESSAGE_NAME(86, GETARENA);
    MESSAGE_NAME(87, GETSESSION);
    MESSAGE_NAME(88, PAGEPLAYER);
    MESSAGE_NAME(89, FRIENDLIST);
    MESSAGE_NAME(90, PEERMSG);
    MESSAGE_NAME(91, PEERPLAYER);
    MESSAGE_NAME(92, DISCONNECTFRIENDS);
    MESSAGE_NAME(93, JOINWAITMODULE);
    MESSAGE_NAME(94, LOGINSESSION);
    MESSAGE_NAME(95, DISCONNECTSESSION);
    MESSAGE_NAME(133, CHANGEFRIEND);
    MESSAGE_NAME(141, ARENANEW);
    MESSAGE_NAME(143, NEWBASICGROUP);
    MESSAGE_NAME(144, ARENAREMOVED);
    MESSAGE_NAME(145, DELETEBASICGROUP);
    MESSAGE_NAME(131, DISTANCEVECTOR);
    MESSAGE_NAME(132, WRAPPEDMESSAGE);
    MESSAGE_NAME(96, PLAYERDISCONNECT);
    MESSAGE_NAME(134, NEWRELFRIEND);
    MESSAGE_NAME(135, DELRELFRIEND);
    MESSAGE_NAME(136, NEWIGNOREFRIEND);
    MESSAGE_NAME(137, DELETEIGNOREFRIEND);
    MESSAGE_NAME(138, ARENACONNECTION);
    MESSAGE_NAME(139, ARENADISCONNECTION);
    MESSAGE_NAME(140, ARENAWAITMODULE);
    MESSAGE_NAME(146, SESSIONSBEGIN);
    MESSAGE_NAME(158, ROUTERPLAYERNEW);
    MESSAGE_NAME(151, ARENA_MESSAGE);
    MESSAGE_NAME(166, UPDATEPLAYERPING);
    MESSAGE_NAME(157, ARENALISTREQUEST);
    MESSAGE_NAME(159, BASEGROUPREQUEST);
    MESSAGE_NAME(179, SLEEP);
    MESSAGE_NAME(180, WAKEUP);
    MESSAGE_NAME(181, SYSTEMPAGE);
    MESSAGE_NAME(189, SESSIONOPEN);
    MESSAGE_NAME(190, SESSIONCLOSE);
    MESSAGE_NAME(169, UPDATEGROUPSIZE);
    MESSAGE_NAME(202, UPDATEGROUPPING);
    MESSAGE_NAME(71, ADMINLOGIN);
    MESSAGE_NAME(199, GETPERSISTANTGROUPINFO);
    MESSAGE_NAME(212, GROUPSZDATA);
    MESSAGE_NAME(211, SETGROUPSZDATA);
    MESSAGE_NAME(192, LOGINCLANMANAGER);
    MESSAGE_NAME(193, DISCONNECTCLANMANAGER);
    MESSAGE_NAME(194, CLANMANAGERPAGE);
    MESSAGE_NAME(195, UPDATECLANPLAYER);
    MESSAGE_NAME(196, PLAYERCLANS);
    MESSAGE_NAME(209, LOBBY_MSG);
    MESSAGE_NAME(210, LOBBYSERVERLOGIN);
    MESSAGE_NAME(216, UPDATEPLAYERGROUPPING);
    default:
        Text << (unsigned int)Message;
    }
}

void DiagnosticLog::AppendLobbyName(unsigned short Message, DiagnosticText& Text)
{
    switch (Message) {
    MESSAGE_NAME(102, LB_CONNECTIONREQUEST);
    MESSAGE_NAME(38, GSSUCCESS);
    MESSAGE_NAME(39, GSFAIL);
    MESSAGE_NAME(105, LB_NEWWAITMODULE);
    MESSAGE_NAME(21, LB_LOBBYLOGIN);
    MESSAGE_NAME(19, LB_LOBBYSRVREMOVED);
    MESSAGE_NAME(54, LB_GROUPNEW);
    MESSAGE_NAME(20, LB_LOBBYSRVNEW);
    MESSAGE_NAME(24, LB_ROOMJOIN);
    MESSAGE_NAME(23, LB_LOBBYJOIN);
    MESSAGE_NAME(8, LB_GROUPLEAVE);
    MESSAGE_NAME(52, LB_GROUPREMOVED);
    MESSAGE_NAME(3, LB_LOBBYSERVERJOIN);
    MESSAGE_NAME(101, LB_URGENTMESSAGE);
    MESSAGE_NAME(103, LB_MEMBERNEW);
    MESSAGE_NAME(104, LB_MEMBERREMOVE);
    MESSAGE_NAME(50, LB_MEMBERGROUPJOIN);
    MESSAGE_NAME(51, LB_MEMBERGROUPLEAVE);
    MESSAGE_NAME(55, LB_GROUPREMOVE);
    MESSAGE_NAME(5, LB_SLEEP);
    MESSAGE_NAME(6, LB_WAKEUP);
    MESSAGE_NAME(12, LB_ROOMCREATE);
    MESSAGE_NAME(11, LB_LOBBYCREATE);
    MESSAGE_NAME(15, LB_GAMESTART);
    MESSAGE_NAME(45, LB_MATCHFINISH);
    MESSAGE_NAME(17, LB_MATCHSTART);
    MESSAGE_NAME(44, LB_PLAYERMATCHSTARTED);
    MESSAGE_NAME(70, LB_PLAYERMATCHFINISHED);
    MESSAGE_NAME(57, LB_GROUPCONFIGUPDATE);
    MESSAGE_NAME(53, LB_GROUPINFO);
    MESSAGE_NAME(27, LB_MASTERNEW);
    MESSAGE_NAME(59, LB_MASTERCHANGE);
    MESSAGE_NAME(62, LB_MATCHSTARTED);
    MESSAGE_NAME(150, LB_GMLOGIN);
    MESSAGE_NAME(151, LB_GMMEMBERSLIST);
    MESSAGE_NAME(152, LB_GMMEMBERNEW);
    MESSAGE_NAME(153, LB_GMMEMBERREMOVE);
    MESSAGE_NAME(154, LB_GMMASTERCHANGE);
    MESSAGE_NAME(155, LB_GMUPDATEGROUPSETTINGS);
    MESSAGE_NAME(32, LB_UPDATEPING);
    MESSAGE_NAME(30, LB_MATCHRESULTS);
    MESSAGE_NAME(31, LB_UPDATEGROUPSETTINGS);
    MESSAGE_NAME(33, LB_GAMEREADY);
    MESSAGE_NAME(34, LB_GAMECONNECTED);
    MESSAGE_NAME(35, LB_GAMEFINISHED);
    MESSAGE_NAME(56, LB_GAMESTARTED);
    MESSAGE_NAME(64, LB_PLAYERBANNEDLIST);
    MESSAGE_NAME(37, LB_GETPLAYERBANNEDLIST);
    MESSAGE_NAME(40, LB_PLAYERUNBAN);
    MESSAGE_NAME(41, LB_GAMEUPDATEINFO);
    MESSAGE_NAME(65, LB_MATCHREADY);
    MESSAGE_NAME(36, LB_PLAYERBAN);
    MESSAGE_NAME(9, LB_GROUPINFOGET);
    MESSAGE_NAME(106, LB_PLAYERGROUPGET);
    MESSAGE_NAME(107, LB_REGISTERSERVER);
    MESSAGE_NAME(108, LB_TERMINATESERVER);
    MESSAGE_NAME(10, LB_PLAYERKICK);
    MESSAGE_NAME(2, LB_LOBBYSERVERADMLOGIN);
    MESSAGE_NAME(14, LB_PARENTGROUPIDGET);
    MESSAGE_NAME(250, LB_GAMESTATS);
    MESSAGE_NAME(68, LB_PLAYERGAMEFINISHED);
    MESSAGE_NAME(69, LB_PLAYERUPDATESTATUS);
    MESSAGE_NAME(251, LB_GETBASICLOBBIESINFO);
    default:
        Text << (unsigned int)Message;
    }
}

#undef MESSAGE_NAME
