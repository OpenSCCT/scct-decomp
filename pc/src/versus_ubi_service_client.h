// versus_ubi_service_client.h -- the ubi.com library's services client, on STLport's containers
//
// The program's type information names clPointerMap, clCounted, clCountedBase, clDataList,
// clPersistentCB, clLadderQueryCB, CLadderRequest, CLadderResults and the containers. Every other
// name is invented.
//
// The classes of versus_ubi_services.h, which stays as it is for the units recorded from it. Here
// a tree iterator is made from a node of its own type, as STLport 4.5 has it, and clPointerMap
// and AlgorithmRequest leave their constructor and destructor to the compiler.

#ifndef VERSUS_UBI_SERVICE_CLIENT_H
#define VERSUS_UBI_SERVICE_CLIENT_H

#include "versus_ubi_cd_key_data.h"

// clPointerMap: a map from a key to an object it deletes.
template <class K, class T>
class clPointerMap : public ExtAlloc::map<K, T, _STL::less<K> > {
public:
    typedef typename ExtAlloc::map<K, T, _STL::less<K> >::iterator iterator;

    virtual ~clPointerMap()
    {
        RemoveAll();
    }

    virtual void RemoveAll()
    {
        Erase( begin(), end() );
    }

    // The compiler numbers this group of overloads backwards: Erase( Key ) has the first slot.
    virtual iterator Erase( iterator Position );
    virtual int Erase( iterator First, iterator Last );
    virtual void Erase( const K& Key );
};

// clCountedBase, clCounted: an object with the number of pointers that share it.
class clCountedBase : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clCountedBase()
    {
    }

    // Release: one pointer fewer; returns how many are left.
    unsigned __int64 Release()
    {
        --Count;
        return Count;
    }

    unsigned __int64 Count;
};

template <class T>
class clCounted : public clCountedBase {
public:
    virtual ~clCounted();

    T* Object;
};

// SharedPointerBase, SharedPointer: a pointer that shares an object with its copies.
template <class T>
class SharedPointerBase : public virtual ExtAlloc::OverrideAllocOperators {
public:
    ~SharedPointerBase()
    {
    }

    clCounted<T>* Shared;
    T* Object;
};

template <class T>
class SharedPointer : public SharedPointerBase<T> {
public:
    ~SharedPointer()
    {
        if ( Shared != 0 && Shared->Release() <= 0 ) {
            delete Shared;
            Shared = 0;
            Object = 0;
        }
    }
};

typedef void ( __stdcall* AlgorithmCallback )( int UserData, int RequestId, int Error,
    const clDataList* Data, int );

// AlgorithmRequest: a call of a remote algorithm that waits for its answer.
class AlgorithmRequest : public virtual ExtAlloc::OverrideAllocOperators {
public:
    int Id;
    SharedPointer<clDataList> Message;
    AlgorithmCallback Callback;
    int UserData;
};

class CLadderRequest : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~CLadderRequest();
};

class CLadderResults : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~CLadderResults();
};

// clPersistentCB: the library's own callbacks for the store of persistent data.
class clPersistentCallbacks {
public:
    virtual void UnkCallback_00() = 0;
};

class clPersistentCB : public clPersistentCallbacks,
    public virtual clExtalloc_Override_Baseclass {
public:
    virtual void UnkCallback_00();

    unsigned char unk_08[0x10];
};

// clLadderQueryCB: the library's own callbacks for the ladders.
class clLadderQueryCallbacks {
public:
    virtual void UnkCallback_00() = 0;
};

class clLadderQueryCB : public clLadderQueryCallbacks,
    public virtual clExtalloc_Override_Baseclass {
public:
    virtual void UnkCallback_00();

    unsigned char unk_08[4];
};

class CConnection;
class CMsgQueue;
class CProxyHandler;

// CCurMessage: a received message.
class CCurMessage : public virtual ExtAlloc::OverrideAllocOperators {
public:
    ~CCurMessage();

    unsigned char Type;
    clDataList* Data;
};

// ServiceProxy: the services behind the router, each found under its name.
class ServiceProxy : public virtual ExtAlloc::OverrideAllocOperators {
public:
    ~ServiceProxy();

    unsigned char unk_04[0x60];
};

// ServiceClient: the ladders, the persistent data and the remote algorithms.
class ServiceClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    ~ServiceClient();

    CConnection* Router;
    ServiceProxy* Proxy;
    CProxyHandler* Handler;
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
    int LastAlgorithmId;
    int AlgorithmState;
    char AlgorithmName[0x21];
    int AlgorithmTime;
    ExtAlloc::list<AlgorithmRequest> AlgorithmQueue;
    ExtAlloc::map<unsigned int, AlgorithmRequest, _STL::less<unsigned int> > Algorithms;
};

#endif
