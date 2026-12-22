// versus_ubi_router_services.h -- what the clients of the ubi.com router's services share
//
// clPointerMap, clExtalloc_Override_Baseclass and the data classes carry their original names
// (type information). The other names are invented.

#ifndef VERSUS_UBI_ROUTER_SERVICES_H
#define VERSUS_UBI_ROUTER_SERVICES_H

#include "versus_ubi_service_data.h"

// clPointerMap: a map from a key to an object it deletes. The overloads of Erase stand here in
// the opposite order to the slots of the image: the compiler numbers a group of them backwards.
template <class K, class T>
class clPointerMap : public ExtAlloc::map<K, T, _STL::less<K> > {
public:
    typedef typename ExtAlloc::map<K, T, _STL::less<K> >::iterator iterator;

    clPointerMap()
    {
    }

    virtual ~clPointerMap();
    virtual void RemoveAll();
    virtual iterator Erase( iterator Position );
    virtual int Erase( iterator First, iterator Last );
    virtual void Erase( const K& Key );
};

// clGSMessage: a received message, its type and its data.
struct clGSMessage {
    static void __stdcall operator delete( void* Memory )
    {
        UbiRelease( Memory );
    }

    ~clGSMessage();

    int unk_00;
    unsigned char Type;
    clDataList* Data;
};

class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clExtalloc_Override_Baseclass();
};

// The router connection the services are reached through.
class RouterConnection {
public:
    bool Send( int MessageType, int Priority, const clDataList& Data );
};

// The services behind the router, each found under its name.
class ServiceProxy {
public:
    bool IsReady();
    bool IsConnected( const char* Service, int, int );
    void Connect( const char* Service, int, int );
    unsigned int Send( const char* Service, int, int, int MessageType, clDataList* Data );
    void Receive( const char* Service, int, int, int Argument );

    unsigned int Send( const char* Service, int MessageType, clDataList* Data )
    {
        return Send( Service, 0, 0, MessageType, Data );
    }

    void Receive( const char* Service, int Argument )
    {
        Receive( Service, 0, 0, Argument );
    }
};

// ServiceClient: what the clients of the services behind the router have in common.
class ServiceClient {
public:
    enum { ResultOk = 0x26, ResultFailed = 0x27 };

    // TakeMessage: makes the next message of a type the current one, or none.
    void TakeMessage( int MessageType );

    // ReadResult: whether the current message answers a request, with its result and error.
    bool ReadResult( unsigned short MessageType, unsigned char* Result, int* Error );

    int unk_00;
    RouterConnection* Router;
    ServiceProxy* Proxy;
    int unk_0c;
    void* Messages;
    clGSMessage* Message;
};

#endif
