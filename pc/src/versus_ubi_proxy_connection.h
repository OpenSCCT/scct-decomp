// versus_ubi_proxy_connection.h -- the ubi.com library's connection to a proxy, which passes
// messages between the game and the services behind it
//
// clProxyConnection, clProxyMessage and clProxyHandler are named by the type information of the
// image. The names of their members are invented; the message names
// come from the texts the connection prints.

#ifndef VERSUS_UBI_PROXY_CONNECTION_H
#define VERSUS_UBI_PROXY_CONNECTION_H

#include "versus_ubi_connect_elem.h"
#include "versus_ubi_empty_text.h"

// GetElapsedMilliseconds: the time since the last call.
unsigned int __stdcall GetElapsedMilliseconds();

// MessageLog: the log of the library. Its functions are recorded by address.
class MessageLog {
public:
    bool Write( int Level, const char* Module, const char* DefaultModule, const char* Source,
        const char* Text );
    bool WriteMessage( int Level, const char* Module, const char* DefaultModule,
        const char* Source, clGSMessage* Message );
};

// clProxyMessage: a message that waits until the proxy can take it.
class clProxyMessage : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clProxyMessage( unsigned short InType, const clDataList& InData )
        : Type( InType )
        , Data( InData )
    {
    }

    unsigned short Type;
    clDataList Data;
};

// clProxyHandler: hears of what a proxy connection receives.
class clProxyHandler : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clProxyHandler()
    {
    }

    virtual void OnLogin( unsigned short ProxyId, unsigned short Result, clDataList* Values )
    {
    }

    virtual void OnJoinWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values )
    {
    }

    virtual void OnLoginWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values )
    {
    }

    virtual void OnMessage( unsigned short ProxyId, unsigned short MessageType, int RequestId,
        clDataList* Values ) = 0;
};

// clProxyConnection: logs in to a proxy, moves on to the module it names and sends requests.
class clProxyConnection : public clConnectElem {
public:
    clProxyConnection( const char* InAddress, unsigned short InPort, clProxyHandler* InHandler,
        MessageLog* InLog, unsigned short InId );
    virtual ~clProxyConnection();
    virtual bool Disconnect();
    virtual void OnLogin( unsigned short ProxyId, unsigned short Result, clDataList* Values );
    virtual void OnJoinWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values );
    virtual void OnLoginWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values );
    virtual void OnMessage( unsigned short ProxyId, unsigned short MessageType, int RequestId,
        clDataList* Values );

    int Request( unsigned short MessageType, clDataList* Values );
    bool Login( const char* User, const char* Password );
    bool Tick( unsigned int Limit );

    bool IsDisconnected() const
    {
        return State == Disconnected;
    }

private:
    enum {
        Disconnected = 0,
        LoggingIn = 1,
        LoggedIn = 2
    };

    int NewRequestId()
    {
        return NextId++;
    }

    bool SendPending();
    void HandleLogin( unsigned short Result, clDataList* Values );
    void HandleJoinWaitModule( unsigned short Result, clDataList* Values );
    void HandleLoginWaitModule( unsigned short Result, clDataList* Values );
    void WriteLog( int Level, const char* Module, const char* DefaultModule, const char* Source,
        const char* Text );
    void WriteMessageLog( int Level, const char* Module, const char* DefaultModule,
        const char* Source, clGSMessage* Message );

    clDataText Address;
    unsigned short Port;
    int State;
    clProxyHandler* Handler;
    int NextId;
    clPointerList<clProxyMessage*> Pending;
    MessageLog* Log;
    unsigned short Id;
};

#endif
