// connection.h -- the ubi.com library's connections to its servers and their messages
//
// CConnection, CConnectionList, CCurMessage, CMsgQueue and clConnectElem are named by the type
// information of the image. The names of their members are invented.

#ifndef CAMPAIGN_UBI_CONNECTION_H
#define CAMPAIGN_UBI_CONNECTION_H

#include "connect_elem.h"
#include "empty_text.h"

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

// UbiCopyText: copies a text with its terminator.
inline void UbiCopyText( char* Target, const char* Source )
{
    strcpy( Target, Source );
}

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

    bool Connect( const char* InAddress, unsigned short InPort, int Receiver, int KeepAliveTime,
        int InId, int InKind );
    bool Close();
    bool Update();
    bool Send( unsigned char Type, unsigned char Priority, const clDataList* Data );
    bool SendSecure( unsigned char Type, unsigned char Priority, const clDataList* Data );
    bool GetLocalAddress( char* Text );
    CCurMessage* GetMessage();

    bool InitializeSecureTransmission()
    {
        return Element->InitializeSecureTransmission();
    }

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

    bool AddConnection( const char* InAddress, unsigned short InPort, int Receiver,
        int KeepAliveTime, int Id, int Kind );
    bool RemoveConnection( int Id );
    int Update();
    bool Send( int Id, unsigned char Type, unsigned char Priority,
        const clDataList* Data );
    bool SendToAll( unsigned char Type, unsigned char Priority, const clDataList* Data );
    CCurMessage* GetMessage();
    CConnection* FindConnection( int Id );
    bool RemoveAllConnections();
    void GetLocalAddress( char* Text );

protected:
    clPointerList<CCurMessage*> Messages;
    char Address[0x81];
};

#endif
