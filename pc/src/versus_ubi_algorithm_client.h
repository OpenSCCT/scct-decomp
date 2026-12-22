// versus_ubi_algorithm_client.h -- the client that has the ubi.com service run algorithms
//
// clCounted, clCountedBase and the data classes carry their original names (type information).
// The other names are invented.

#ifndef VERSUS_UBI_ALGORITHM_CLIENT_H
#define VERSUS_UBI_ALGORITHM_CLIENT_H

#include "versus_ubi_router_services.h"

// clCountedBase: how many pointers share an object.
class clCountedBase : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clCountedBase()
        : Count( 0 )
    {
    }

    virtual ~clCountedBase()
    {
    }

    unsigned __int64 AddReference()
    {
        return ++Count;
    }

    unsigned __int64 RemoveReference()
    {
        return --Count;
    }

    unsigned __int64 Count;
};

// clCounted: an object and the number of pointers that share it.
template <class T>
class clCounted : public clCountedBase {
public:
    clCounted( T* InObject )
        : Object( InObject )
    {
    }

    virtual ~clCounted()
    {
        delete Object;
    }

    T* Object;
};

// SharedPointerBase: the count a pointer shares with its copies.
template <class T>
class SharedPointerBase : public virtual ExtAlloc::OverrideAllocOperators {
public:
    SharedPointerBase()
        : Shared( 0 )
    {
    }

    ~SharedPointerBase()
    {
    }

    clCounted<T>* Shared;
};

// SharedPointer: a pointer that shares its object with its copies; the last one deletes it.
template <class T>
class SharedPointer : public SharedPointerBase<T> {
public:
    SharedPointer( T* InObject )
    {
        Set( InObject );
    }

    SharedPointer( const SharedPointer& Other )
    {
        *this = Other;
    }

    ~SharedPointer()
    {
        Release();
    }

    void operator=( const SharedPointer& Other )
    {
        if ( Shared != Other.Shared ) {
            Release();
            Shared = Other.Shared;
            AddReference();
            Object = Shared != 0 ? Shared->Object : 0;
        }
    }

    void Set( T* InObject )
    {
        Release();
        Shared = InObject != 0 ? new clCounted<T>( InObject ) : 0;
        AddReference();
        Object = InObject;
    }

    void AddReference()
    {
        if ( Shared != 0 ) {
            Shared->AddReference();
        }
    }

    void Release()
    {
        if ( Shared != 0 && Shared->RemoveReference() <= 0 ) {
            delete Shared;
            Shared = 0;
            Object = 0;
        }
    }

    T* operator->() const
    {
        return Object;
    }

    T* Get() const
    {
        return Object;
    }

    T* Object;
};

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

// AlgorithmClient: sends calls of the algorithms of a set and hands out what they give back.
class AlgorithmClient : public ServiceClient {
public:
    enum { MessageCall = 0x601 };
    enum { StateClosed = 0, StateStart = 1, StateAsked = 2, StateReady = 3 };
    enum { NameSize = 0x20 };
    enum {
        Ok = 0x2230000,
        ErrorOpen = 0x82235000,
        ErrorClosed = 0x82235001,
        ErrorDisconnected = 0x82236214,
        ErrorBadAnswer = 0x8223ffff
    };

    int Open( const char* InName );
    int Close();
    int Tick( int Argument );
    int StartCall( int Function, const AlgorithmValue* Values, int Count,
        AlgorithmCallback Callback, void* UserData, unsigned int* CallId );
    void AskService();
    void Connect();
    void SendCall( const AlgorithmCall& NewCall );
    bool ReadAnswer( unsigned short MessageType, unsigned int* AnsweredId, unsigned char* Result,
        int* Error, clDataList* Data );
    void FailCalls();
    bool HandleAnswer();

    bool IsProxyReady()
    {
        return Proxy != 0 && Proxy->IsReady();
    }

    unsigned char unk_18[0x58];
    unsigned int NextId;
    int State;
    char Name[NameSize + 1];
    int LastCallTime;
    ExtAlloc::list<AlgorithmCall> Queue;
    AlgorithmCalls Sent;
};

#endif
