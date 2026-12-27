// proxy_connection.h -- the ubi.com library's connection to a proxy, which passes
// messages between the game and the services behind it
//
// clProxyConnection, clProxyMessage and clProxyHandler are named by the type information of the
// image. The names of their members are invented; the message names
// come from the texts the connection prints.

#ifndef CAMPAIGN_UBI_PROXY_CONNECTION_H
#define CAMPAIGN_UBI_PROXY_CONNECTION_H

#include "elapsed_clock.h"
#include "connect_elem.h"
#include "empty_text.h"

class DiagnosticLog;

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

    virtual void OnMessage( unsigned short ProxyId, unsigned short MessageType, unsigned int RequestId,
        clDataList* Values ) = 0;
};

// clProxyConnection: logs in to a proxy, moves on to the module it names and sends requests.
class clProxyConnection : public clConnectElem {
public:
    clProxyConnection( const char* InAddress, unsigned short InPort, clProxyHandler* InHandler,
        DiagnosticLog* InLog, unsigned short InId );
    virtual ~clProxyConnection();
    virtual bool Disconnect();
    virtual void OnLogin( unsigned short ProxyId, unsigned short Result, clDataList* Values );
    virtual void OnJoinWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values );
    virtual void OnLoginWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values );
    virtual void OnMessage( unsigned short ProxyId, unsigned short MessageType, unsigned int RequestId,
        clDataList* Values );

    void SetServer( const char* InAddress, unsigned short InPort, DiagnosticLog* InLog,
        clProxyHandler* InHandler );
    unsigned int Request( unsigned short MessageType, clDataList* Values );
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

    unsigned int NewRequestId()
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
    void WriteMessageLog( int Level, const char* Module, const char* DefaultModule,
        const char* Source, unsigned char Message, unsigned char Sender, unsigned char Receiver,
        clDataList* Data );

    clDataText Address;
    unsigned short Port;
    int State;
    clProxyHandler* Handler;
    int NextId;
    clPointerList<clProxyMessage*> Pending;
    DiagnosticLog* Log;
    unsigned short Id;
};

#endif
