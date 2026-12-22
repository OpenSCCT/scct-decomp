// versus_ubi_address_service.h -- the ubi.com library's address service: it asks a server which
// address and port the outside world sees a game's socket under
//
// clGameSocket is a name from the type information of the image. The other names are invented.

#ifndef VERSUS_UBI_ADDRESS_SERVICE_H
#define VERSUS_UBI_ADDRESS_SERVICE_H

#include "versus_ubi_message_data.h"
#include "versus_ubi_pointer_map.h"

enum {
    UBI_SUCCESS = 0x2220000,
    UBI_ALREADY_STARTED = 0x82225000,
    UBI_NOT_STARTED = 0x82225001,
    UBI_CONNECTION_LOST = 0x82225004,
    UBI_CONNECTION_FAILED = 0x82226211
};

enum {
    MESSAGE_ADDRESS_SERVICE = 0xdd
};

extern "C" {
    long __cdecl time( long* Result );
    __declspec( dllimport ) unsigned long __stdcall htonl( unsigned long Value );
    __declspec( dllimport ) unsigned long __stdcall ntohl( unsigned long Value );
    char* __cdecl strncpy( char* Target, const char* Source, size_t Size );
}

void __cdecl UbiDebugPrint( const char* Format, ... );
void __stdcall ResolveAddress( const char* Name, unsigned int* Address );

// A server to connect to.
struct UbiServer {
    char Name[0x82];
    unsigned short Port;
};

struct UbiMappedAddress {
    unsigned int Address;
    unsigned short Port;
};

typedef void ( __stdcall *UbiSendFunction )( unsigned char Handle, const int* Context,
    const void* Data, int Size, const UbiMappedAddress* Address );
typedef void ( __stdcall *UbiAnswerFunction )( unsigned char Handle, int Result,
    const int* Context, const UbiMappedAddress* Address );

// clGSMessage: a message as it came from the connection.
class clGSMessage {
public:
    virtual ~clGSMessage();

    unsigned char unk_04[9];
    unsigned char Type;
    unsigned char unk_0e[6];
    clDataList* Data;
};

// clSRPGSClient: a message connection over the library's reliable protocol.
class clSRPGSClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clSRPGSClient( int KeepAliveTime, int unk_a1, int unk_a2, int Timeout );
    virtual ~clSRPGSClient();
    virtual bool Connect( const char* Name, unsigned short Port, unsigned short LocalPort );
    virtual bool Disconnect();
    virtual clGSMessage* ReadMessage();

    bool Tick();
    bool IsConnected();
    bool Send( int Type, const clDataList* Data );

    unsigned char unk_08[0x70 - 8];
};

class UbiAddressConnection;

// clGameSocket: a socket of the game whose outside address is asked for. The game sends the
// packets itself, through a function it gives.
class clGameSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum SocketState {
        New = 0,
        WaitingForToken = 1,
        SendingToken = 2,
        Answered = 3,
        Failed = 4
    };

    clGameSocket( unsigned char InHandle, UbiSendFunction InSend, const int* InSendContext,
        UbiAnswerFunction InAnswer, const int* InAnswerContext,
        UbiAddressConnection* InConnection );
    ~clGameSocket();

    void Tick();
    void RequestToken();
    void SetToken( int InTokenId, unsigned short ServerPort );
    void SetAddress( unsigned int Address, unsigned short Port );
    void SendToken();
    void Fail();

    int State;
    unsigned char Handle;
    int TokenId;
    unsigned long LastSendTime;
    unsigned long* Token;           // in the byte order of the network
    UbiMappedAddress ServerAddress;
    UbiSendFunction Send;
    const int* SendContext;
    UbiAnswerFunction Answer;
    const int* AnswerContext;
    UbiAddressConnection* Connection;
};

typedef clPointerMap<unsigned char, clGameSocket*> UbiGameSocketMap;

// UbiGameSockets: the sockets asked for, by the handle the game knows them by.
class UbiGameSockets : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiGameSockets( UbiAddressConnection* InConnection );
    ~UbiGameSockets();

    void TickAll();
    void FailAll();
    unsigned char Add( UbiSendFunction Send, const int* SendContext, UbiAnswerFunction Answer,
        const int* AnswerContext );
    void SetToken( unsigned char Handle, int TokenId, unsigned short ServerPort );
    void SetAddress( unsigned char Handle, unsigned int Address, unsigned short Port );

    UbiGameSocketMap* Sockets;
    unsigned char LastHandle;
    UbiAddressConnection* Connection;
};

// UbiAddressConnection: the connection to the address server.
class UbiAddressConnection : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiAddressConnection( const UbiServer* Server, unsigned short InLocalPort,
        const clDataText& InUser, const clDataText& InGame, const clDataText& InVersion,
        int Timeout );
    ~UbiAddressConnection();

    bool Connect();
    void Tick();
    void HandleMessage( const clDataList* Message );
    void HandleToken( const clDataList* Values );
    void HandleAddress( const clDataList* Values );
    bool RequestToken( unsigned char Handle );

    clSRPGSClient* Link;
    UbiGameSockets* Sockets;
    char ServerName[0x82];
    unsigned short ServerPort;
    unsigned short LocalPort;
    unsigned int ServerAddress;
    clDataText User;
    clDataText Game;
    clDataText Version;
};

// UbiAddressService: the whole service.
class UbiAddressService : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiAddressService( const UbiServer* Server, unsigned short LocalPort,
        const clDataText& User, const clDataText& Game, const clDataText& Version,
        int Timeout );
    ~UbiAddressService();

    bool Connect();
    void Tick();
    bool AddSocket( unsigned char* Handle, UbiSendFunction Send, const int* SendContext,
        UbiAnswerFunction Answer, const int* AnswerContext );

    UbiAddressConnection* Connection;
    UbiGameSockets* Sockets;
};

#endif
