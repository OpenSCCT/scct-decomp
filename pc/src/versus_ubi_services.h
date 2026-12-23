// versus_ubi_services.h -- the services client of the ubi.com library, on its own containers
//
// The program's type information names clPointerMap, clCounted, clCountedBase, clDataList,
// clPersistentCB, clLadderQueryCB, CLadderRequest, CLadderResults and the containers. Every other
// name is invented.

#ifndef VERSUS_UBI_SERVICES_H
#define VERSUS_UBI_SERVICES_H

#include "versus_ubi_callbacks.h"
#include "versus_stlport_tree.h"
#include "versus_ubi_message_data.h"
#include "versus_ubi_pointer_map.h"
#include "versus_ubi_ladder_request.h"
#include "versus_ubi_ladder_results.h"
#include "versus_ubi_service_proxy.h"
#include "versus_ubi_shared_pointer.h"

extern "C" void* __cdecl memset( void* Memory, int Value, size_t Count );
extern "C" int __cdecl strcmp( const char* A, const char* B );
#pragma intrinsic( memset, strcmp )

// AlgorithmValue: a value an algorithm takes or gives back.
struct AlgorithmValue {
    enum { Number = 0 };

    int Type;
    int Value;
};

typedef void ( __stdcall* AlgorithmCallback )( void* UserData, unsigned int CallId, int Result,
    AlgorithmValue* Values, int Count );

// AlgorithmCall: a call that waits to be sent or to be answered.
class AlgorithmCall : public virtual ExtAlloc::OverrideAllocOperators {
public:
    static void* __stdcall operator new( size_t Size )
    {
        return UbiAllocate( Size );
    }

    static void* __stdcall operator new( size_t, void* Where )
    {
        return Where;
    }

    static void __stdcall operator delete( void* Memory )
    {
        UbiRelease( Memory );
    }

    static void __stdcall operator delete( void*, void* )
    {
    }

    AlgorithmCall( unsigned int InId, SharedPointer<clDataList> InMessage,
        AlgorithmCallback InCallback, void* InUserData )
        : Id( InId )
        , Message( InMessage )
        , Callback( InCallback )
        , UserData( InUserData )
    {
    }

    unsigned int Id;
    SharedPointer<clDataList> Message;
    AlgorithmCallback Callback;
    void* UserData;
};

typedef ExtAlloc::map<unsigned int, AlgorithmCall, _STL::less<unsigned int> > AlgorithmCalls;

// ServiceClient: the ladders, the persistent data and the remote algorithms.
class ServiceClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { MessageService = 0xcc };
    enum {
        MessagePersistentRead = 0x401,
        MessagePersistentStored = 0x402,
        MessageLadderAnswer = 0x501,
        MessageAlgorithmCall = 0x601
    };
    enum { ResultOk = 0x26, ResultFailed = 0x27 };
    enum { ErrorDisconnected = 0x37, ErrorFailed = 0x3f, ErrorBadAnswer = 0x40 };
    enum { StateClosed = 0, StateStart = 1, StateAsked = 2, StateReady = 3 };
    enum { AlgorithmNameSize = 0x20 };
    enum {
        AlgorithmOk = 0x2230000,
        AlgorithmErrorOpen = 0x82235000,
        AlgorithmErrorClosed = 0x82235001,
        AlgorithmErrorDisconnected = 0x82236214,
        AlgorithmErrorBadAnswer = 0x8223ffff
    };

    ServiceClient();
    ~ServiceClient();

    // TakeMessage: makes the next message of a type the current one, or none.
    void TakeMessage( int MessageType );

    // ReadResult: whether the current message answers a request, with its result and error.
    bool ReadResult( unsigned short MessageType, unsigned char* Result, int* Error );
    CCurMessage* GetMessage();
    bool Open( CConnection* InRouter, CMsgQueue* InMessages, clProxyHandler* InHandler,
        const char* Name, const char* Password );
    void Close();
    void OnRouterLost();
    bool OnMessage01( unsigned char* Result, int* Error );
    bool OnMessage02( unsigned char* Result, int* Error );
    bool OnMessagec8();
    void OnMessage66();
    void OnMessage5d();
    bool OnMessage4d();
    bool OnMessagec9();
    bool OnMessage( unsigned short MessageType );

    bool ReadPersistentSize( int* Size );
    bool ReadPersistentStored( unsigned char* Result, int* Error, int* RequestId );
    bool ReadPersistentData( unsigned char* Result, int* Error, int* RequestId, char* Data,
        int* Size );
    bool SetPersistentCallbacks( clPersistentCB* InCallbacks );
    bool HandlePersistentStored();
    bool HandlePersistentRead();

    // OpenLadders: accepts any language and does nothing.
    bool OpenLadders( const char* Language );
    bool AskLadderService();
    bool DisconnectLadders();
    void OnLadderService( unsigned char Result, int Error );
    void OnLadderServiceLost();
    bool CloseLadders();
    bool TickLadders( int Milliseconds );
    int SendLadderRequest();
    bool HandleLadderAnswer();
    bool ReadLadderAnswer( unsigned char* Result, int* Error, int* RequestId );
    bool AskLadder( const char* Name, int In2c, int In30 );
    bool AskLadderPlayer( const char* PlayerName, int Count );
    bool AskLadderPlayers( const char** PlayerNames, unsigned int Count, bool bExact );
    bool AskLadderRange( int First, int Count );
    bool SetLadderGroup( const char* Group, bool InC9 );
    bool SetLadderFields( const char** FieldNames, unsigned int Count );
    bool GetLadderSize( unsigned int RequestId, int* Size );
    bool GetResultCount( unsigned int RequestId, int* Count );
    bool SeekResult( unsigned int RequestId, unsigned int Index );
    bool NextResult( unsigned int RequestId );
    bool GetResultNumber( unsigned int RequestId, const char* Name, int* Value );
    bool GetResultText( unsigned int RequestId, const char* Name, char* Value );
    void DropResults( unsigned int RequestId );
    bool SetLadderCallbacks( clLadderQueryCB* InCallbacks );

    int OpenAlgorithms( const char* InName );
    int CloseAlgorithms();
    int TickAlgorithms( int Milliseconds );
    int CallAlgorithm( int Function, const AlgorithmValue* Values, int Count,
        AlgorithmCallback Callback, void* UserData, unsigned int* CallId );
    void AskAlgorithmService();
    void DisconnectAlgorithms();
    void SendAlgorithmCall( const AlgorithmCall& NewCall );
    bool ReadAlgorithmAnswer( unsigned short MessageType, unsigned int* AnsweredId,
        unsigned char* Result, int* Error, clDataList* Data );
    void OnAlgorithmService( unsigned char Result, int Error );
    void OnAlgorithmServiceLost();
    bool HandleAlgorithmAnswer();

    // Whether the services can be called.
    bool IsProxyReady()
    {
        return Proxy != 0 && Proxy->IsReady();
    }

    bool IsLadderState( int InState ) const
    {
        return LadderState == InState;
    }

    CConnection* Router;
    ServiceProxy* Proxy;
    clProxyHandler* Handler;
    CMsgQueue* Messages;
    CCurMessage* Message;
    clPersistentCB* PersistentCallbacks;
    bool bUserPersistentCallbacks;
    clLadderQueryCB* LadderCallbacks;
    bool bUserLadderCallbacks;
    int LastRequestId;
    CLadderRequest* Request;
    clPointerMap<unsigned int, CLadderResults*> Results;
    clPointerMap<unsigned int, clDataList*> Waiting;
    ExtAlloc::map<unsigned int, unsigned int, _STL::less<unsigned int> > Sent;
    int LastSendTime;
    int LadderState;
    unsigned int NextAlgorithmId;
    int AlgorithmState;
    char AlgorithmName[AlgorithmNameSize + 1];
    int LastCallTime;
    ExtAlloc::list<AlgorithmCall> AlgorithmQueue;
    AlgorithmCalls Algorithms;
};

#endif
