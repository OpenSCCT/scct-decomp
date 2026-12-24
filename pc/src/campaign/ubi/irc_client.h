// irc_client.h -- the chat client of the ubi.com library
//
// clIRCEngine speaks the protocol of an IRC server over an enciphered connection, clGLIRCLib adds
// the chat rooms of the game service. Both class names and their bases come from the type
// information of the image. All other names are invented; the names of the commands are the texts
// of the program.

#ifndef CAMPAIGN_UBI_IRC_CLIENT_H
#define CAMPAIGN_UBI_IRC_CLIENT_H

#include "crypto.h"
#include "tcp_protocol.h"

enum {
    IrcMaxParameters = 15,
    IrcLineSize = 513,                          // 512 characters and the closing zero
    IrcTextSize = 512,
    IrcPacketSize = 0x2000,
    IrcNickSize = 10,
    IrcChannelSize = 201,
    IrcKeySize = 24,
    IrcMaxTextLength = 256,
    IrcMaxNames = 50,
    IrcMaxReplies = 600,
    IrcMaxCommands = 80,
    IrcFirstErrorReply = 400
};

// The replies of a server the client answers to.
enum {
    IrcReplyWelcome = 1,
    IrcReplyAway = 301,
    IrcReplyBack = 305,
    IrcReplyNowAway = 306,
    IrcReplyNames = 353,
    IrcReplyEndOfNames = 366
};

enum {
    IrcCommandNone = 0,
    IrcCommandAway = 1,
    IrcCommandError = 2,
    IrcCommandNick = 3,
    IrcCommandOper = 4,
    IrcCommandPass = 5,
    IrcCommandQuit = 6,
    IrcCommandSquit = 7,
    IrcCommandUser = 8,
    IrcCommandInvite = 11,
    IrcCommandJoin = 12,
    IrcCommandKick = 13,
    IrcCommandList = 14,
    IrcCommandMode = 15,
    IrcCommandName = 16,
    IrcCommandPart = 17,
    IrcCommandTopic = 18,
    IrcCommandAdmin = 21,
    IrcCommandDns = 22,
    IrcCommandHash = 23,
    IrcCommandHelp = 24,
    IrcCommandInfo = 25,
    IrcCommandMotd = 26,
    IrcCommandLinks = 27,
    IrcCommandLusers = 28,
    IrcCommandMap = 29,
    IrcCommandStats = 30,
    IrcCommandTime = 31,
    IrcCommandTrace = 32,
    IrcCommandVersion = 33,
    IrcCommandClose = 41,
    IrcCommandConnect = 42,
    IrcCommandDie = 43,
    IrcCommandGline = 44,
    IrcCommandKill = 45,
    IrcCommandRehash = 46,
    IrcCommandRestart = 47,
    IrcCommandSettime = 48,
    IrcCommandCnotice = 51,
    IrcCommandCprivmsg = 52,
    IrcCommandNotice = 53,
    IrcCommandPrivmsg = 54,
    IrcCommandSilence = 55,
    IrcCommandWallchops = 56,
    IrcCommandWallops = 57,
    IrcCommandIson = 61,
    IrcCommandUserhost = 62,
    IrcCommandUserip = 63,
    IrcCommandWho = 64,
    IrcCommandWhois = 65,
    IrcCommandWhowas = 66,
    IrcCommandPing = 71,
    IrcCommandPong = 72,
    IrcCommandRping = 73,
    IrcCommandUping = 74,
    IrcCommandAuth = 75,
    IrcCommandIam = 76
};

// An unnumbered command and its parameters: the first place is the name of the command.
typedef char* IrcLine[IrcMaxParameters + 1];

// clIRCEngine: the connection to the server and the table of what to do with its lines.
class clIRCEngine : public clTCPProtocol {
public:
    typedef void ( clIRCEngine::*Handler )( char* Prefix, char** Parameters );

    clIRCEngine();
    virtual ~clIRCEngine();

    bool Open();
    bool SetCommandHandler( short Command, Handler InHandler );
    bool SetReplyHandler( short Reply, Handler InHandler );
    bool SendLine( short Command, char** Line );
    bool Dispatch( char* Prefix, char* Command, char** Parameters );
    bool ParseLine( char* Line );
    bool Update();
    bool Connect( const char* InHost, unsigned short InPort );
    bool Disconnect();
    bool Login( const char* ServerPassword, const char* InNick, const char* InPassword,
        const char* RealName );

    unsigned int ConnectTime;
    char Nick[IrcNickSize];
    char Password[IrcNickSize];
    char Host[130];
    unsigned short Port;
    Handler Replies[IrcMaxReplies];
    Handler Commands[IrcMaxCommands];
    Handler AnyLine;                            // sees every line before the tables do
    CryptoAlgorithm* Cipher;
    unsigned char unk_20e0[8];
};

// IrcStyle: how the player's own messages look. The name goes scrambled to the server.
struct IrcStyle {
    char Name[32];
    int Color;
    int Size;
    int unk_28;
    int unk_2c;
    char Font[132];
};

// clGLIRCLib: chat in the rooms of the lobby, in private groups and between two players.
class clGLIRCLib : public clIRCEngine {
public:
    typedef void ( __stdcall *TextCallback )( char* Text );
    typedef void ( __stdcall *EventCallback )();
    typedef void ( __stdcall *ReplyCallback )( char* Nick, char* Text );
    typedef void ( __stdcall *JoinCallback )( char* Nick, int LobbyId, int GroupId );
    typedef void ( __stdcall *PartCallback )( char* Nick, int LobbyId, int GroupId, char* Reason );
    typedef void ( __stdcall *NamesCallback )( int LobbyId, int GroupId, char** Names,
        short Count );
    typedef void ( __stdcall *GroupMessageCallback )( char* Nick, char* Name, int LobbyId,
        int GroupId, char* Text, int Color, int Size, int unk_28, int unk_2c, char* Font );
    typedef void ( __stdcall *PrivateMessageCallback )( char* Nick, char* Name, char* Text,
        int Color, int Size, int unk_28, int unk_2c, char* Font );

    clGLIRCLib();
    virtual ~clGLIRCLib();

    bool Open( const char* Name );
    bool FormatText( char* Out, int Size, const char* Text );
    bool FormatAction( char* Out, int Size, const char* Text );
    bool FormatRequest( char* Out, int Size, const char* Name, const char* Text );
    void AddKey( const char* Channel, const char* Key );
    char* FindKey( const char* Channel );
    void RemoveKey( const char* Channel );
    char* GetName( char* Out );

    void HandleAnyLine( char* Prefix, char** Line );
    void HandleUnknown( char* Prefix, char** Parameters );
    void HandleMessage( char* Prefix, char** Parameters );
    void HandleWelcome( char* Prefix, char** Parameters );
    void HandleNowAway( char* Prefix, char** Parameters );
    void HandleBack( char* Prefix, char** Parameters );
    void HandleJoin( char* Prefix, char** Parameters );
    void HandlePart( char* Prefix, char** Parameters );
    void HandleQuit( char* Prefix, char** Parameters );
    void HandleAway( char* Prefix, char** Parameters );
    void HandleError( char* Prefix, char** Parameters );
    void HandleNames( char* Prefix, char** Parameters );
    void HandleEndOfNames( char* Prefix, char** Parameters );
    void HandleAuth( char* Prefix, char** Parameters );

    IrcStyle Style;
    int NameCount;
    int GroupId;
    int LobbyId;
    bool bCollectingNames;
    bool bLobbyNames;
    char* Names[IrcMaxNames];
    char Keys[0x801];                           // the channels that need a key, each with its key
    char Key[27];
    TextCallback OnError;
    TextCallback OnAnyLine;
    TextCallback OnUnknown;
    EventCallback OnWelcome;
    EventCallback OnBack;
    EventCallback OnNowAway;
    ReplyCallback OnQuit;
    JoinCallback OnJoin;
    PartCallback OnPart;
    ReplyCallback OnAway;
    GroupMessageCallback OnGroupMessage;
    PrivateMessageCallback OnPrivateMessage;
    GroupMessageCallback OnGroupAction;
    PrivateMessageCallback OnPrivateAction;
    NamesCallback OnNames;
};

// The chat client in use.
extern clGLIRCLib* IrcClient;

bool __cdecl MakeIrcLine( char** Line, int Count, ... );
bool __stdcall FormatIrcLine( char* Out, short Command, char** Line );
int __stdcall FindIrcCommand( const char* Name );
const char* __stdcall GetIrcCommandName( short Command );

char* __stdcall MakeChatChannel( char* Out, int ChannelId );
char* __stdcall MakeLobbyChannel( char* Out, int LobbyId, int GroupId );
char* __stdcall MakePrivateChannel( char* Out, int GroupId );
char* __stdcall MakeIrcAnswer(
    char* Out, int Size, int Challenge, const char* Nick, const char* Password );
char* __stdcall ScrambleName( char* Out, const char* Name );
char* __stdcall UnscrambleName( char* Out, const char* Name );
int __stdcall FindNameDigit( char Digit );
char* __stdcall MakeHexText( const unsigned char* Bytes, unsigned int Count );

#endif
