// versus_ubi_service_replies.h -- what the services behind the ubi.com router answer
//
// clDataList, clPersistentCB and clLadderQueryCB are named by the program's type information.
// Every other name is invented; a function named after a number reads the message with that
// number.

#ifndef VERSUS_UBI_SERVICE_REPLIES_H
#define VERSUS_UBI_SERVICE_REPLIES_H

#include "versus_ubi_message_data.h"

extern "C" void* __cdecl memset( void* Memory, int Value, size_t Count );
extern "C" int __cdecl strcmp( const char* A, const char* B );
#pragma intrinsic( memset, strcmp )

class CMsgQueue;
class CProxyHandler;

// CConnection: the connection to the router.
class CConnection {
public:
    bool SendSecure( int Type, int Priority, const clDataList* Data );
};

// CCurMessage: a received message.
class CCurMessage : public virtual ExtAlloc::OverrideAllocOperators {
public:
    CCurMessage( unsigned char InType, const clDataList* InData, int InSource );

    unsigned char Type;
    clDataList* Data;
    int unk_0c;
    int unk_10;
    int unk_14;
    int Source;
};

// clPersistentCB: what hears from the store of persistent data.
class clPersistentCB {
public:
    virtual void OnReady( unsigned char Result, int Error ) = 0;
    virtual void OnLost() = 0;
};

// ServiceProxy: the services behind the router, each found under its name.
class ServiceProxy {
public:
    void AddServer( unsigned short Id, const char* Address, unsigned short Port );
    void AddService( unsigned short Server, const char* Name, int unk_a2, unsigned short Kind,
        unsigned short Group );
    bool OpenService( const char* Name, unsigned short Kind, unsigned short Group );
    void FailService( const char* Name, unsigned short Kind, unsigned short Group );
    bool OpenServer( unsigned short Id );
    void FailServer( unsigned short Id, int Error );
    bool GetServiceName( unsigned short Id, char* Name );
    void SetReady( unsigned short Id );
};

// ServiceClient: the ladders, the persistent data and the remote algorithms.
class ServiceClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { MessageService = 0xcc };
    enum { ResultOk = 0x26, ResultFailed = 0x27 };
    enum { ErrorDisconnected = 0x37 };

    void TakeMessage( int MessageType );
    bool ReadResult( unsigned short MessageType, unsigned char* Result, int* Error );
    bool OnMessage01( unsigned char* Result, int* Error );
    bool OnMessage02( unsigned char* Result, int* Error );
    bool OnMessagec8();
    bool OnMessage4d();
    bool OnMessagec9();

    void OnLadderService( unsigned char Result, int Error );
    void OnLadderServiceLost();
    void OnAlgorithmService( unsigned char Result, int Error );
    void OnAlgorithmServiceLost();

    CConnection* Router;
    ServiceProxy* Proxy;
    CProxyHandler* Handler;
    CMsgQueue* Messages;
    CCurMessage* Message;
    clPersistentCB* PersistentCallbacks;
};

#endif
