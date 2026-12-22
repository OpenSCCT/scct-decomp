// versus_ubi_link.h -- the message connection the ubi.com library keeps over its reliable protocol

#ifndef VERSUS_UBI_LINK_H
#define VERSUS_UBI_LINK_H

#include "versus_srp_endpoint.h"

// guess: the header each message starts with. The functions are recorded by address.
int __stdcall GetMessageSize( const unsigned char* Header ) throw();
int __stdcall GetMessageKind( const unsigned char* Header ) throw();

void __cdecl UbiDebugPrint( const char* Format, ... );
void __stdcall ResolveAddress( const char* Name, unsigned int* Address );

// The names of the classes with virtual functions come from the type information of the image.
// The names of their members are invented.

class UbiKeyRing;

class clMessage : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clMessage();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual bool Decode( const unsigned char* Data, int Size );

    unsigned char unk_08[4];
    bool bInternal;
    unsigned char Type;
    unsigned char unk_0e[2];
    unsigned int unk_10;
    unsigned int unk_14;
};

class clGSMessage : public clMessage {
public:
    clGSMessage( UbiKeyRing* Keys );
};

class clGameMessage : public clMessage {
public:
    clGameMessage( UbiKeyRing* Keys );

    unsigned int unk_18;
};

// A message waiting to be sent, already encoded.
class clSendElement {
public:
    unsigned char unk_00[8];
    unsigned char* Data;
    int Size;
};

namespace ExtAlloc {
    // list: guess: size() is STLport's, which walks the nodes. It stands here because the
    // shared header of the library's containers does not declare it.
    template <class T>
    class list : public _STL::list<T> {
    public:
        size_t size() const
        {
            size_t Result = 0;

            for ( _STL::list_node<T>* Node = Header.Data->Next; Node != Header.Data;
                Node = Node->Next ) {
                ++Result;
            }
            return Result;
        }
    };
}

template <class T>
class clPointerList : public ExtAlloc::list<T>, public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clPointerList();
    virtual void RemoveAll();
    virtual void RemoveFirst();
    virtual void RemoveLast();
};

class clSendMsgQueue : public clPointerList<clSendElement*> {
public:
    unsigned short Count;
};

class clRcvElement;

class clRcvMsgQueue : public clPointerList<clRcvElement*> {
public:
    clMessage* Take();
    bool Add( clMessage* Message );

    unsigned short Count;
};

// guess: the reliable protocol as the library's connections see it. It calls back into its own
// class through the pointers to members it keeps.
class clSRProtocol : public SrpConnection {
public:
    typedef bool ( SrpConnection::*Operation )();
    typedef int ( SrpConnection::*SendOperation )( const unsigned char* Data, int Size );

    enum { Connected = 4 };

    clSRProtocol();
    virtual ~clSRProtocol();
    virtual bool Connect( unsigned int Address, unsigned short Port, unsigned int Timeout,
        int unk_arg4 );
    bool Read( unsigned char* Data, int Size, bool bPeek );

    int State;
    Operation Disconnect;
    Operation Close;
    Operation Tick;
    SendOperation Send;
    unsigned int unk_168;
    unsigned int unk_16c;
    unsigned int Timeout;
    unsigned int unk_174;
    unsigned int KeepAliveTime;
    unsigned char unk_17c[0x248 - 0x17c];
};

class clSRPClient : public clSRProtocol {
public:
    clSRPClient()
    {
    }

    virtual ~clSRPClient();
};

// guess: a connection that carries messages.
class clConnectElem : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clConnectElem( void* Socket, int unk_arg2, int unk_arg3, int unk_arg4, int unk_arg5,
        int unk_arg6 );
    virtual ~clConnectElem();
    virtual bool Connect( const char* Name, unsigned short Port, unsigned int Timeout ) = 0;
    virtual bool Disconnect();
    virtual clMessage* ReadMessage();
    void HandleKeyMessage( int Kind );

    unsigned char unk_08[0x30 - 8];
    clSendMsgQueue Outgoing;
    clRcvMsgQueue Incoming;
    UbiKeyRing* Keys;
    unsigned char unk_54[0x10];
    unsigned int Address;
    unsigned short unk_68;
};

// guess: a message connection over a reliable link it owns.
class clSRPGSConnect : public clConnectElem {
public:
    clSRPGSConnect( clSRProtocol* InLink, int InKeepAliveTime, int unk_arg3, int unk_arg4,
        int InTimeout );
    virtual ~clSRPGSConnect();
    virtual bool Disconnect();
    virtual clMessage* ReadMessage();
    bool Tick();
    bool IsConnected();
    bool SendMessages();
    bool ReceiveMessages();

    int SendData( const unsigned char* Data, int Size )
    {
        return ( Link->*Link->Send )( Data, Size );
    }

    clSRProtocol* Link;
};

class clSRPGSClient : public clSRPGSConnect {
public:
    clSRPGSClient( int KeepAliveTime, int unk_arg2, int unk_arg3, int Timeout );
    virtual ~clSRPGSClient();
    virtual bool Connect( const char* Name, unsigned short Port, unsigned int Timeout );
};

#endif
