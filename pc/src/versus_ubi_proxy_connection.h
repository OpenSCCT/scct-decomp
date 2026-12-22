// versus_ubi_proxy_connection.h -- the ubi.com library's connection to a proxy, which passes
// messages between the game and the services behind it
//
// clProxyConnection, clConnectElem, clProxyMessage, clProxyHandler and clGSMessage are named by
// the type information of the image. The names of their members are invented; the message names
// come from the texts the connection prints.

#ifndef VERSUS_UBI_PROXY_CONNECTION_H
#define VERSUS_UBI_PROXY_CONNECTION_H

#include "versus_ubi_message_data.h"

// GetElapsedMilliseconds: the time since the last call.
unsigned int __stdcall GetElapsedMilliseconds();

void __cdecl UbiDebugPrint( const char* Format, ... );

// The library's empty string.
extern char EmptyText[];

// clGSMessage: a message as it came from the connection.
class clGSMessage {
public:
    virtual ~clGSMessage();

    unsigned char unk_04[9];
    unsigned char Type;
    unsigned char unk_0e[6];
    clDataList* Data;
};

// MessageLog: the log of the library. Its functions are recorded by address.
class MessageLog {
public:
    bool Write( int Level, const char* Module, const char* DefaultModule, const char* Source,
        const char* Text );
    bool WriteMessage( int Level, const char* Module, const char* DefaultModule,
        const char* Source, clGSMessage* Message );
};

// clConnectElem: the socket below a connection, with its queues of messages.
class clConnectElem : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clConnectElem( int unk_a0, int unk_a1, int unk_a2, int unk_a3, int unk_a4, int unk_a5,
        int unk_a6 );
    virtual ~clConnectElem();
    virtual bool Connect( const char* Address, unsigned short Port, int LocalPort );
    virtual bool Disconnect();
    virtual clGSMessage* GetMessage();

    bool Update();
    bool Send( unsigned short Type, unsigned char Receiver, unsigned char Priority,
        const clDataList* Data );

    unsigned char unk_08[0x64];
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
    virtual ~clProxyHandler();
    virtual void OnLogin( unsigned short ProxyId, unsigned short Result, clDataList* Values );
    virtual void OnJoinWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values );
    virtual void OnLoginWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values );
    virtual void OnMessage( unsigned short ProxyId, unsigned short MessageType, int RequestId,
        clDataList* Values );
};

// UbiAssignableText: the library's text with the assignment of a C string, which the shared
// header of its strings does not declare.
class UbiAssignableText : public clDataText {
public:
    UbiAssignableText& operator=( const char* Text )
    {
        return Assign( Text, Text + strlen( Text ) );
    }

private:
    static char* Copy( char* To, const char* From, size_t Count )
    {
        return Count == 0 ? To : (char*)memcpy( To, From, Count );
    }

    UbiAssignableText& Assign( const char* First, const char* Last )
    {
        int Count = Last - First;

        if ( (size_t)Count <= size() ) {
            Copy( _M_start, First, Count );
            erase( _M_start + Count, _M_finish );
        } else {
            Copy( _M_start, First, size() );
            append( First + size(), Last );
        }
        return *this;
    }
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

    UbiAssignableText Address;
    unsigned short Port;
    int State;
    clProxyHandler* Handler;
    int NextId;
    clPointerList<clProxyMessage*> Pending;
    MessageLog* Log;
    unsigned short Id;
};

#endif
