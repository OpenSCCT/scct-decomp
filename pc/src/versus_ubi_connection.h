// versus_ubi_connection.h -- the ubi.com library's connections to its servers and their messages
//
// CConnection, CConnectionList, CCurMessage, CMsgQueue and clConnectElem are named by the type
// information of the image. The names of their members are invented.

#ifndef VERSUS_UBI_CONNECTION_H
#define VERSUS_UBI_CONNECTION_H

#include "versus_ubi_message_data.h"

extern "C" {
    __declspec( dllimport ) void* __stdcall CreateMutexA( void* Attributes, int bInitialOwner,
        const char* Name );
    __declspec( dllimport ) unsigned long __stdcall WaitForSingleObject( void* Handle,
        unsigned long Milliseconds );
    __declspec( dllimport ) int __stdcall ReleaseMutex( void* Mutex );
    __declspec( dllimport ) int __stdcall CloseHandle( void* Handle );
}

enum {
    WAIT_FOREVER = 0xffffffff
};

// The types of message a queue looks into: a lobby message carries another type in its data, a
// success or a failure the type of the request it answers.
enum {
    MESSAGE_SUCCESS = 0x26,
    MESSAGE_FAILURE = 0x27,
    MESSAGE_LOBBY = 0xcc,
    MESSAGE_LOBBY_SERVER = 0xd1
};

// The library's empty string.
extern char unk_10c74eec[];

// UbiCopyText: copies a text with its terminator.
inline void UbiCopyText( char* Target, const char* Source )
{
    strcpy( Target, Source );
}

// clGSMessage: a message as it came from the connection.
class clGSMessage {
public:
    virtual ~clGSMessage();

    unsigned char unk_04[9];
    unsigned char Type;
    unsigned char unk_0e[6];
    clDataList* Data;
};

// clConnectElem: the socket below a connection, with its queues of messages.
class clConnectElem : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clConnectElem( int unk_a0, int unk_a1, int unk_a2, int unk_a3, int unk_a4, int unk_a5,
        int unk_a6 );
    virtual ~clConnectElem();
    virtual bool Connect( const char* Address, unsigned short Port, int LocalPort );

    bool Update();
    bool Send( int Type, int Receiver, int Priority, const clDataList* Data );
    bool SendSecure( int Type, int Receiver, int Priority, const clDataList* Data );
    clGSMessage* GetMessage();

    unsigned char unk_08[0x4c];
    bool bSecure;
    unsigned char unk_55[0x17];
};

// CCurMessage: a received message, its type and its data.
class CCurMessage : public virtual ExtAlloc::OverrideAllocOperators {
public:
    CCurMessage( unsigned char InType, const clDataList* InData, int InServerId );
    CCurMessage( const CCurMessage& Other );
    ~CCurMessage();

    unsigned char Type;
    clDataList* Data;
    int unk_0c;
    int unk_10;
    int unk_14;
    int ServerId;
};

// CMsgQueue: the messages received and not yet read.
class CMsgQueue : public virtual ExtAlloc::OverrideAllocOperators {
public:
    CMsgQueue();
    virtual ~CMsgQueue();

    void Clear();
    void Add( CCurMessage* Message );

    // Take: removes the first message of a type; null when there is none.
    CCurMessage* Take( unsigned short Type );

    // GetFirstType: the type of the oldest message, 0 when there is none.
    unsigned short GetFirstType();

private:
    ExtAlloc::list<CCurMessage*> Messages;
    void* Mutex;
};

// CConnection: a connection to one server.
class CConnection : public virtual ExtAlloc::OverrideAllocOperators {
public:
    CConnection();
    ~CConnection();

    bool Connect( const char* InAddress, unsigned short InPort, int unk_a2, int unk_a3, int InId,
        int InKind );
    bool Update();
    bool Send( int Type, int Priority, const clDataList* Data );
    bool SendSecure( int Type, int Priority, const clDataList* Data );
    CCurMessage* GetMessage();

    int GetId() const
    {
        return Id;
    }

    clConnectElem* Element;
    int Id;
    int Kind;
    char Address[0x84];
    int Port;
};

// CConnectionList: the connections to several servers, in the order of their numbers.
class CConnectionList : public clPointerList<CConnection*> {
public:
    CConnectionList();
    virtual ~CConnectionList();

    bool AddConnection( const char* InAddress, unsigned short InPort, int unk_a2, int unk_a3,
        int Id, int Kind );
    bool RemoveConnection( int Id );
    int Update();
    bool Send( int Id, int Type, int Priority, const clDataList* Data );
    bool SendToAll( int Type, int Priority, const clDataList* Data );
    CCurMessage* GetMessage();
    CConnection* FindConnection( int Id );

protected:
    clPointerList<CCurMessage*> Messages;
    char Address[0x81];
};

#endif
