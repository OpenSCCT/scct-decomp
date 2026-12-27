// services.h -- the services client of the ubi.com library, on its own containers
//
// The program's type information names clPointerMap, clCounted, clCountedBase, clDataList,
// clPersistentCB, clLadderQueryCB, CLadderRequest, CLadderResults and the containers. Every other
// name is invented.

#ifndef CAMPAIGN_UBI_SERVICES_H
#define CAMPAIGN_UBI_SERVICES_H

#include "ubi_callbacks.h"
#include "../lib/stlport/stlport_tree.h"
#include "message_data.h"
#include "pointer_map.h"
#include "ladder_request.h"
#include "ladder_results.h"
#include "service_proxy.h"
#include "shared_pointer.h"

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
    enum {
        MessagePersistentRead = 0x401,
        MessagePersistentStored = 0x402,
        MessageLadderAnswer = 0x501,
        MessageAlgorithmCall = 0x601
    };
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
        const char* Name, const char* Version );
    void Close();
    void OnRouterLost();
    bool OnMessage01( unsigned char* Result, int* Error );
    bool OnMessage02( unsigned char* Result, int* Error );
    bool OnServiceReady();
    void OnLogin();
    void OnJoinWaitModule();
    bool OnLoginWaitModule();
    bool OnServiceLost();
    bool OnMessage( unsigned short MessageType );

    bool ReadPersistentSize( int* Size );
    bool ReadPersistentStored( unsigned char* Result, int* Error, unsigned int* RequestId );
    bool ReadPersistentData( unsigned char* Result, int* Error, unsigned int* RequestId, char* Data,
        int* Size );
    bool SetPersistentCallbacks( clPersistentCB* InCallbacks );
    bool HandlePersistentStored();
    bool HandlePersistentRead();
    bool TickPersistentData( int Milliseconds );
    bool AskPersistentService();
    bool DisconnectPersistent();
    int ReadPrivateData( const char* PlayerName, const char* Group, int First, int Second );
    int StorePrivateData( const char* PlayerName, const char* Group, int First, int Second,
        const char* Data, int Size );
    int ReadPublicData( const char* PlayerName, const char* Group, int First, int Second );
    int StorePublicData( const char* PlayerName, const char* Group, int First, int Second,
        const char* Data, int Size );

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
    bool AskLadderPlaces( int First, int Count );
    bool AskLadderPlayer( const char* PlayerName, int Count );
    bool AskLadderPlayers( const char** PlayerNames, unsigned int Count, bool bExact );
    bool AskLadderRange( int First, int Count );
    bool SetLadderGroup( const char* Group, bool InC9 );
    bool SetLadderFields( const char** FieldNames, unsigned int Count );
    bool SetLadderConditions( const CLadderCondition** Conditions, unsigned int Count );
    bool GetLadderProperty( unsigned int RequestId, const char* Name, char* Value );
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
    int CallAlgorithm( unsigned int Function, const AlgorithmValue* Values, int Count,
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

    // The game's own functions, one by one.
    bool SetPersistentReadyCallback( clPersistentCB::ReadyProc Callback );
    bool SetPersistentLostCallback( clPersistentCB::LostProc Callback );
    bool SetPersistentStoredCallback( clPersistentCB::StoredProc Callback );
    bool SetPersistentReadCallback( clPersistentCB::ReadProc Callback );
    bool SetLadderAnswerCallback( clLadderQueryCB::AnswerProc Callback );

    CConnection* Router;
    ServiceProxy* Proxy;
    clProxyHandler* Handler;
    CMsgQueue* Messages;
    CCurMessage* Message;
    clPersistentCB* PersistentCallbacks;
    bool bUserPersistentCallbacks;
    clLadderQueryCB* LadderCallbacks;
    bool bUserLadderCallbacks;
    unsigned int LastRequestId;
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
