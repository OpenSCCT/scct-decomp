// online_ubi_views.h -- what the game's online client uses of the ubi.com library
//
// The library's own headers bring its container library along. The game's client uses the one of
// the compiler. Both cannot stand in one file, so the types and functions between the two are
// declared again here.
#ifndef CAMPAIGN_NETZ_ONLINE_UBI_VIEWS_H
#define CAMPAIGN_NETZ_ONLINE_UBI_VIEWS_H

#include "../ubi/ubi_callbacks.h"
#include "../ubi/socket.h"

struct UbiClients;
class CCDKeyProcess;

enum { INADDR_NONE = -1 };

// VIEW: the part of the Windows sockets that ubi/host_address.h declares
extern "C" {
__declspec(dllimport) hostent *__stdcall gethostbyname(const char *Name);
__declspec(dllimport) unsigned long __stdcall inet_addr(const char *Text);
}

// VIEW: class clGLClient, to be joined with ubi/gl_client.h
class clGLClient : public clLoginCallbacks,
                   public clFriendsCallbacks,
                   public clLobbyCallbacks,
                   public clPersistentCallbacks,
                   public clLadderQueryCallbacks {
public:
    clGLClient();
    virtual ~clGLClient();
    bool OpenRouter(const char *Address, unsigned short Port);
    int SendAddIgnoreFriend(const char *Name);
    int SendDelIgnoreFriend(const char *Name);
    int SendIgnoreList();
    bool OpenLobby(const char *Name, signed char Flag, unsigned short LocalPort);
    bool SendCreateRoom(int GroupId, int ServerId, const char *Name, const char *Game,
        unsigned short Kind, unsigned short MaxPlayers, unsigned short MaxVisitors,
        const char *Info, int InfoSize, const char *SecondBlock, int SecondBlockSize,
        const char *Password, const char *Version, const char *GameVersion);
    bool SendUpdateGroupSettings(int RoomId, int ServerId, signed char unk_a2, signed char unk_a3,
        signed char unk_a4, int MaxPlayers, int MaxVisitors, const char *Password, const void *Info,
        int InfoSize, const void *SecondBlock, int SecondBlockSize);
    bool SendLogin(const char *Name, const char *Password, const char *Version, bool bFlag);
    bool SendJoinRoom(int RoomId, int ServerId, const char *Password, bool bFlag,
        const char *GameVersion, int Flags);
    bool SendGameReady(int RoomId, int ServerId, const void *Block, int BlockSize,
        unsigned short Kind, const char *Text);
    bool TickAccounts(unsigned int Limit, unsigned int DispatchLimit);
    bool CloseRouter();
    bool SendLoginWaitModule(const char *Name);
    bool SendJoinWaitModule();
    bool SendPlayerInfo(const char *Name);
    bool SendModifyUser(const char *Password, const char *First, const char *Second,
        const char *Third, const char *Fourth);
    bool SendNewUserRequest(const char *Version, const char *Name, const char *Password,
        const char *First, const char *Second, const char *Third, const char *Fourth);
    bool SendMessageOfTheDay(const char *Language);
    bool TickQueries(unsigned int Limit, unsigned int DispatchLimit);
    bool SendDisconnectFriends();
    bool SendLoginFriends(int First, int Second);
    bool SendAddFriend(const char *Name, const char *Text, int Number);
    bool SendDelFriend(const char *Name);
    bool SendPeerPlayer(const char *Name, const void *Info, int InfoSize);
    bool TickLobby(unsigned int Limit, unsigned int DispatchLimit);
    bool CloseLobby();
    bool ConfirmLobbyServer(int ServerId);
    bool SendJoinLobby(int GroupId, int ServerId, const char *Password, int Flags);
    bool SendLeaveGroup(int GroupId, int ServerId);
    bool SendGetGroupInfo(int GroupId, int ServerId, int Number);
    bool SendStartMatch(int RoomId, int ServerId, unsigned int Number);
    bool SendFinishMatch(int RoomId, int ServerId);
    bool SendKickPlayer(int RoomId, int ServerId, const char *Name, const char *Reason);
    bool SendGameFinished(int RoomId, int ServerId);
    bool SendGameConnected(int RoomId, int ServerId);
    bool SendStartGame(int RoomId, int ServerId);
    bool SendBanPlayer(int RoomId, int ServerId, const char *Name, const char *Reason);
    bool SendUnbanPlayer(int RoomId, int ServerId, const char *Name);
    bool SendChangePlayerInfo(const void *Info, int InfoSize);
    bool SendFriendList();
    bool SendPagePlayer(const char *Name, const char *Text);
    bool SendStatusChange(int First, int Second);
    bool SendNewMaster(int RoomId, int ServerId, const char *Name);
    bool SendUpdateGameInfo(int RoomId, int ServerId, const char *Info, int InfoSize,
        unsigned short Kind, const char *Text);
    bool GetLocalAddressText(char *Text);

    UbiClients *Clients;                                        // 0x14
};

// VIEW: struct UbiServer, to be joined with ubi/address_service.h
struct UbiServer {
    char Name[0x82];
    unsigned short Port;
};

// VIEW: struct UbiMappedAddress, to be joined with ubi/address_service.h
struct UbiMappedAddress {
    unsigned int Address;
    unsigned short Port;
};

typedef void (__stdcall *UbiSendFunction)(unsigned char Handle, const int *Context,
                                          const void *Data, int Size,
                                          const UbiMappedAddress *Address);
typedef void (__stdcall *UbiAnswerFunction)(unsigned char Handle, int Result, const int *Context,
                                            const UbiMappedAddress *Address);

// VIEW: struct UbiAddress, to be joined with ubi/cd_key_process.h
struct UbiAddress {
    char Host[129];
    unsigned short Port;
};

// A CD key with the game that it belongs to.
// VIEW: struct CdKeyText, to be joined with ubi/cd_key_process.h
struct CdKeyText {
    char Game[33];
    char Key[24];
};

// What an activation gives: an identity and the key that goes with it.
// VIEW: struct CdKeyActivation, to be joined with ubi/cd_key_process.h
struct CdKeyActivation {
    unsigned char Id[16];
    char Key[24];
};

// VIEW: struct CdKeyResult, to be joined with ubi/cd_key_process.h
struct CdKeyResult {
    unsigned Request;
    bool bSuccess;
    unsigned short Error;
};

typedef void (__stdcall *ActivationCallback)(const CdKeyResult &, const UbiAddress *,
                                             const unsigned char *, const unsigned char *);
typedef void (__stdcall *AuthorizationCallback)(const CdKeyResult &, const UbiAddress *,
                                                const unsigned char *);
typedef void (__stdcall *ValidationCallback)(const CdKeyResult &, const UbiAddress *,
                                             const unsigned char *, unsigned long,
                                             const unsigned char *);
typedef void (__stdcall *StatusCallback)(const UbiAddress *, const unsigned char *);

// The CD key requests, as ubi/cd_key_api.h declares them.
CCDKeyProcess *__stdcall UbiCreateCdKeyProcess(unsigned short Port);
void UbiReleaseCdKeyProcesses();
unsigned char __stdcall UbiHasCdKeySocket(CCDKeyProcess *Process);
void __stdcall UbiCdKeyRelease(CCDKeyProcess *Process);
bool __stdcall UbiCdKeyTick(CCDKeyProcess *Process, unsigned long Budget);
unsigned __stdcall UbiCdKeyValidate(CCDKeyProcess *Process, const UbiAddress *To,
                                    const unsigned char *AuthorizationId, const char *Name,
unsigned short Timeout);
unsigned __stdcall UbiCdKeyDisconnect(CCDKeyProcess *Process, const UbiAddress *To,
                                      const unsigned char *AuthorizationId);
unsigned __stdcall UbiCdKeyAnswerStatus(CCDKeyProcess *Process, const UbiAddress *To,
                                        unsigned char *AuthorizationId,
                                        unsigned long Status);
unsigned __stdcall UbiCdKeyActivate(CCDKeyProcess *Process, const UbiAddress *To,
                                    const CdKeyText *Key,
                                    unsigned short Timeout);
unsigned __stdcall UbiCdKeyAuthorize(CCDKeyProcess *Process, const UbiAddress *To,
                                     const CdKeyActivation *Activation,
                                     unsigned short Timeout);
bool __stdcall UbiCdKeySetActivationCallback(CCDKeyProcess *Process, ActivationCallback Callback);
bool __stdcall UbiCdKeySetAuthorizationCallback(CCDKeyProcess *Process,
                                                AuthorizationCallback Callback);
bool __stdcall UbiCdKeySetValidationCallback(CCDKeyProcess *Process, ValidationCallback Callback);
bool __stdcall UbiCdKeySetStatusCallback(CCDKeyProcess *Process, StatusCallback Callback);

// The address service, as ubi/address_service_sockets.cpp defines it.
int __stdcall StartAddressService(const UbiServer *Server, unsigned short LocalPort,
                                  const char *User,
                                  const char *Game, const char *Version, int Timeout);
int __stdcall StopAddressService();
int __stdcall TickAddressService();
int __stdcall RequestSocketAddress(unsigned char *Handle, UbiSendFunction Send, const int *Context,
                                   UbiAnswerFunction Answer, const int *AnswerContext);

// The addresses of this computer, as ubi/host_address.h declares them.
bool __stdcall GetLocalAddress(char *Address, char *Broadcast, int Kind, int Index);

// The list of servers, as ubi/configuration.cpp defines it.
bool __stdcall OpenConfiguration(const char **Text);
bool __stdcall ReadServerAddress(int Kind, int Index, char *Address, unsigned short *Port);
void CloseConfiguration();

// The chat, as ubi/irc_api.cpp defines it.
typedef void (__stdcall *IrcTextCallback)(char *Text);
typedef void (__stdcall *IrcEventCallback)();
typedef void (__stdcall *IrcReplyCallback)(char *Nick, char *Text);
typedef void (__stdcall *IrcJoinCallback)(char *Nick, int LobbyId, int GroupId);
typedef void (__stdcall *IrcPartCallback)(char *Nick, int LobbyId, int GroupId, char *Reason);
typedef void (__stdcall *IrcNamesCallback)(int LobbyId, int GroupId, char **Names, short Count);
typedef void (__stdcall *IrcGroupMessageCallback)(char *Nick, char *Name, int LobbyId, int GroupId,
                                                  char *Text, int Color, int Size, int unk_28,
                                                  int unk_2c, char *Font);
typedef void (__stdcall *IrcPrivateMessageCallback)(char *Nick, char *Name, char *Text, int Color,
                                                    int Size, int unk_28, int unk_2c, char *Font);
bool __stdcall OpenIrc(const char *Name);
bool __stdcall UpdateIrc();
bool __stdcall ConnectIrc(const char *Host, unsigned short Port);
bool __stdcall DisconnectIrc();
bool __stdcall LoginIrc(const char *Nick, const char *Password, const char *RealName);
bool __stdcall QuitIrc(const char *Reason);
bool __stdcall JoinLobbyChat(int GroupId, int LobbyId);
bool __stdcall PartLobbyChat(int GroupId, int LobbyId, const char *Reason);
bool __stdcall SendLobbyMessage(int GroupId, int LobbyId, const char *Text);
void __stdcall SetIrcOnWelcome(IrcEventCallback Callback);
void __stdcall SetIrcOnNowAway(IrcEventCallback Callback);
void __stdcall SetIrcOnBack(IrcEventCallback Callback);
void __stdcall SetIrcOnQuit(IrcReplyCallback Callback);
void __stdcall SetIrcOnJoin(IrcJoinCallback Callback);
void __stdcall SetIrcOnPart(IrcPartCallback Callback);
void __stdcall SetIrcOnNames(IrcNamesCallback Callback);
void __stdcall SetIrcOnGroupMessage(IrcGroupMessageCallback Callback);
void __stdcall SetIrcOnGroupAction(IrcGroupMessageCallback Callback);
void __stdcall SetIrcOnPrivateMessage(IrcPrivateMessageCallback Callback);
void __stdcall SetIrcOnPrivateAction(IrcPrivateMessageCallback Callback);
void __stdcall SetIrcOnAway(IrcReplyCallback Callback);
void __stdcall SetIrcOnError(IrcTextCallback Callback);
void __stdcall SetIrcOnAnyLine(IrcTextCallback Callback);

// The server browser's library, as ubi/ase_server.h declares it.
void AseStop();
int AseStart(int Port, int bHeartbeat, const char *Address);
int AseUpdate();

#endif // CAMPAIGN_NETZ_ONLINE_UBI_VIEWS_H
