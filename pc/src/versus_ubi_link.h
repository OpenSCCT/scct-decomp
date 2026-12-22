// versus_ubi_link.h -- the message connection the ubi.com library keeps over its reliable protocol

#ifndef VERSUS_UBI_LINK_H
#define VERSUS_UBI_LINK_H

#include "versus_srp_endpoint.h"

class UbiKeyRing;

// guess: the header each message starts with. The functions are recorded by address.
int __stdcall GetMessageSize( const unsigned char* Header ) throw();
int __stdcall GetMessageKind( const unsigned char* Header ) throw();

void __cdecl UbiDebugPrint( const char* Format, ... );
void __stdcall ResolveAddress( const char* Name, unsigned int* Address );

// guess: a message of the library. The names are invented.
class UbiMessage : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~UbiMessage();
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

class UbiPlainMessage : public UbiMessage {
public:
    UbiPlainMessage( UbiKeyRing* Keys );
};

class UbiGameMessage : public UbiMessage {
public:
    UbiGameMessage( UbiKeyRing* Keys );

    unsigned int unk_18;
};

// A message waiting to be sent, already encoded.
struct UbiPendingMessage {
    unsigned char unk_00[8];
    unsigned char* Data;
    int Size;
};

// guess: the list with STLport's size(), which walks the nodes. It stands apart from _STL::list
// only because the shared header of the library's containers does not declare that member.
template <class T>
class TUbiCountedList : public _STL::list<T> {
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

template <class T>
class TUbiMessageQueue : public TUbiCountedList<T*>, public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~TUbiMessageQueue();
    virtual void RemoveAll();
    virtual void RemoveFirst();
    virtual void RemoveLast();

    unsigned short Count;
};

class UbiSendQueue : public TUbiMessageQueue<UbiPendingMessage> {
public:
};

class UbiReceiveQueue : public TUbiMessageQueue<UbiMessage> {
public:
    UbiMessage* Take();
    bool Add( UbiMessage* Message );
};

// guess: the reliable protocol as the library's connections see it. It calls back into its own
// class through the pointers to members it keeps. The names are invented.
class SrpLink : public SrpConnection {
public:
    typedef bool ( SrpConnection::*Operation )();
    typedef int ( SrpConnection::*SendOperation )( const unsigned char* Data, int Size );

    enum { Connected = 4 };

    SrpLink();
    virtual ~SrpLink();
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

class UbiSrpLink : public SrpLink {
public:
    UbiSrpLink()
    {
    }

    virtual ~UbiSrpLink();
};

// guess: a connection that carries messages. The names are invented.
class UbiMessageLink : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiMessageLink( void* Socket, int unk_arg2, int unk_arg3, int unk_arg4, int unk_arg5,
        int unk_arg6 );
    virtual ~UbiMessageLink();
    virtual bool Connect( const char* Name, unsigned short Port, unsigned int Timeout ) = 0;
    virtual bool Disconnect();
    virtual UbiMessage* ReadMessage();
    void HandleKeyMessage( int Kind );

    unsigned char unk_08[0x30 - 8];
    UbiSendQueue Outgoing;
    UbiReceiveQueue Incoming;
    UbiKeyRing* Keys;
    unsigned char unk_54[0x10];
    unsigned int Address;
    unsigned short unk_68;
};

// guess: a message connection over a reliable link it owns.
class UbiReliableLink : public UbiMessageLink {
public:
    UbiReliableLink( SrpLink* InLink, int InKeepAliveTime, int unk_arg3, int unk_arg4,
        int InTimeout );
    virtual ~UbiReliableLink();
    virtual bool Disconnect();
    virtual UbiMessage* ReadMessage();
    bool Tick();
    bool IsConnected();
    bool SendMessages();
    bool ReceiveMessages();

    int SendData( const unsigned char* Data, int Size )
    {
        return ( Link->*Link->Send )( Data, Size );
    }

    SrpLink* Link;
};

class UbiSrpMessageLink : public UbiReliableLink {
public:
    UbiSrpMessageLink( int KeepAliveTime, int unk_arg2, int unk_arg3, int Timeout );
    virtual ~UbiSrpMessageLink();
    virtual bool Connect( const char* Name, unsigned short Port, unsigned int Timeout );
};

#endif
