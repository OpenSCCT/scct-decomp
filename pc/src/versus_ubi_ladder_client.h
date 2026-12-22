// versus_ubi_ladder_client.h -- the client that asks the ubi.com ladder service for ladders
//
// clLadderQueryCallbacks, clLadderQueryCB, CLadderRequest, CLadderResults and the data classes
// carry their original names (type information). The other names are invented.

#ifndef VERSUS_UBI_LADDER_CLIENT_H
#define VERSUS_UBI_LADDER_CLIENT_H

#include "versus_ubi_router_services.h"
#include "versus_ubi_ladder_request.h"

// The values of a request.
inline int GetKind( const CLadderRequest* Request )
{
    return Request->Kind;
}

inline unsigned int GetFlags( const CLadderRequest* Request )
{
    return Request->Flags;
}

inline unsigned int GetCount( const CLadderRequest* Request )
{
    return Request->Count;
}

inline int GetFirst( const CLadderRequest* Request )
{
    return Request->First;
}

inline char** GetPlayers( const CLadderRequest* Request )
{
    return Request->Players;
}

inline char** GetTexts( const CLadderRequest* Request )
{
    return Request->Texts;
}

inline unsigned int GetTextCount( const CLadderRequest* Request )
{
    return Request->TextCount;
}

inline char** GetFields( const CLadderRequest* Request )
{
    return Request->Fields;
}

inline unsigned int GetFieldCount( const CLadderRequest* Request )
{
    return Request->FieldCount;
}

inline int GetUnk2c( const CLadderRequest* Request )
{
    return Request->unk_2c;
}

inline int GetUnk30( const CLadderRequest* Request )
{
    return Request->unk_30;
}

inline bool GetUnkC9( const CLadderRequest* Request )
{
    return Request->unk_c9;
}

// CLadderResults: the answer to one request.
class CLadderResults {
public:
    enum Result {
        Done = 0,
        BadMessage = 1,
        NotANumber = 4,
        NoEntry = 5,
        NoSuchName = 6,
        Failed = 7
    };

    virtual ~CLadderResults();

    static int Create( clDataList& Message, CLadderResults** Results );

    int Seek( unsigned int Index );
    int Next();
    bool IsAtEnd();
    int GetId() const;
    int GetNumber( const clDataText& Name, int* Value );
    int GetText( const clDataText& Name, clDataText& Value );
};

// clLadderQueryCallbacks: what the game implements to hear from the ladder service.
class clLadderQueryCallbacks {
public:
    virtual void OnAnswer( unsigned char Result, int Error, int RequestId ) = 0;
};

// clLadderQueryCB: the callbacks the library falls back on, which it owns.
class clLadderQueryCB : public clLadderQueryCallbacks,
    public virtual clExtalloc_Override_Baseclass {
public:
    virtual void OnAnswer( unsigned char Result, int Error, int RequestId );
};

// LadderClient: sends the requests for ladders and hands out what is answered.
class LadderClient : public ServiceClient {
public:
    enum { MessageAnswer = 0x501 };
    enum { ErrorDisconnected = 0x37, ErrorFailed = 0x3f, ErrorBadAnswer = 0x40 };
    enum { StateStart = 1, StateAsked = 2, StateReady = 3 };

    bool Connect();
    bool AskService();
    void OnService( unsigned char Result, int Error );
    void FailRequests();
    bool Reset();
    bool Tick( int Argument );
    int SendRequest();
    bool ReadAnswer( unsigned char* Result, int* Error, int* RequestId );
    bool NewRequest( const char* Name, int In2c, int In30 );
    bool AskPlayer( const char* PlayerName, int Count );
    bool AskPlayers( const char** PlayerNames, unsigned int Count, bool bExact );
    bool AskRange( int First, int Count );
    bool SetGroup( const char* Group, bool InC9 );
    bool SetFields( const char** FieldNames, unsigned int Count );
    bool Seek( unsigned int RequestId, unsigned int Index );
    bool Next( unsigned int RequestId );
    bool GetNumber( unsigned int RequestId, const char* Name, int* Value );
    bool GetText( unsigned int RequestId, const char* Name, char* Value );
    bool SetCallbacks( clLadderQueryCB* InCallbacks );

    bool IsState( int InState ) const
    {
        return State == InState;
    }

    // Whether the service can be called.
    bool IsProxyReady()
    {
        return Proxy != 0 && Proxy->IsReady();
    }

    int unk_18;
    int unk_1c;
    clLadderQueryCB* Callbacks;
    bool bUserCallbacks;
    int LastRequestId;
    CLadderRequest* Request;
    clPointerMap<unsigned int, CLadderResults*> Results;
    clPointerMap<unsigned int, clDataList*> Waiting;
    ExtAlloc::map<unsigned int, unsigned int, _STL::less<unsigned int> > Sent;
    int LastSendTime;
    int State;
};

#endif
