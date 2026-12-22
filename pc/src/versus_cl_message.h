// versus_cl_message.h -- the messages of the ubi.com online library
//
// clMessage, clGSMessage, clGameMessage, clGSEncryptMessage and clDataSerialize, with their
// base classes, are named by the type information of the image. The names of the members and of
// the message header are invented; the offsets and the sizes are the binary's.

#ifndef VERSUS_CL_MESSAGE_H
#define VERSUS_CL_MESSAGE_H

#include "versus_ubi_message_data.h"

// UbiMessageHeader: what every message starts with on the wire. A message to the services has
// two four-bit addresses after the type, a message of a game the number of its receiver.
struct UbiMessageHeader {
    // The helpers of the header, at file offsets 0x25f040 to 0x25f1a0.
    static unsigned long __stdcall GetSize( UbiMessageHeader* Header );
    static int __stdcall GetPriority( UbiMessageHeader* Header );
    static unsigned char __stdcall GetType( UbiMessageHeader* Header );
    static int __stdcall GetSender( UbiMessageHeader* Header );
    static int __stdcall GetReceiver( UbiMessageHeader* Header );
    static unsigned short __stdcall GetPlayer( UbiMessageHeader* Header );
    static void __stdcall SetSize( UbiMessageHeader* Header, unsigned long Size );
    static void __stdcall SetKind( UbiMessageHeader* Header, unsigned char Kind );
    static void __stdcall SetPriority( UbiMessageHeader* Header, unsigned char Priority );
    static void __stdcall SetType( UbiMessageHeader* Header, unsigned char Type );
    static void __stdcall SetSender( UbiMessageHeader* Header, unsigned char Sender );
    static void __stdcall SetReceiver( UbiMessageHeader* Header, unsigned char Receiver );
    static void __stdcall SetPlayer( UbiMessageHeader* Header, unsigned short Player );

    unsigned char Size[3];                  // of the whole message, the highest byte first
    unsigned char Flags;                    // the kind of message and its priority
    unsigned char Type;
    unsigned char Addresses;                // the sender in the high half, the receiver in the low
};

enum {
    UBI_SERVICE_HEADER_SIZE = 6,
    UBI_GAME_HEADER_SIZE = 7,
    UBI_PRIORITY_FIELD = 0x3f,
    UBI_PRIORITY_MASK = 0x1f,
    UBI_PRIORITY_REPLACE = 0x20             // the message may make room for a newer one
};

// UbiMessageKeys: the keys a connection enciphers its messages with, at file offset 0x261b90.
class UbiMessageKeys;

// clDataSerialize: writes a list of data as bytes and reads it back.
class clDataSerialize : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clDataSerialize();
    virtual ~clDataSerialize();

    void Save( const clDataList* List, clDataBin* Bytes );
    bool Load( clDataBin* Bytes, clDataList* List );
};

// clMessage: the base of every message.
class clMessage : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Kind { Service, Game, EncryptedService };

    clMessage( UbiMessageKeys* InKeys )
        : Keys( InKeys )
    {
    }

    virtual ~clMessage()
    {
    }

    virtual unsigned char* Encode( unsigned* Size ) = 0;
    virtual void Format( clDataText& Output );
    virtual void Print();
    virtual bool Decode( const unsigned char* Bytes, unsigned Size ) = 0;
    virtual void Encipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
        unsigned* OutputSize ) = 0;
    virtual void Decipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
        unsigned* OutputSize ) = 0;

    UbiMessageKeys* Keys;
    unsigned char MessageKind;
    unsigned char Type;
    unsigned char Priority;                 // UBI_PRIORITY_MASK and UBI_PRIORITY_REPLACE
};

// clGSMessage: a message to or from one of the ubi.com services.
class clGSMessage : public clMessage {
public:
    clGSMessage( UbiMessageKeys* InKeys, unsigned char InType, unsigned char InPriority,
        unsigned char InSender, unsigned char InReceiver, const clDataList* InData );
    clGSMessage( UbiMessageKeys* InKeys );
    virtual ~clGSMessage();

    virtual unsigned char* Encode( unsigned* Size );
    virtual void Format( clDataText& Output );
    virtual void Print();
    virtual bool Decode( const unsigned char* Bytes, unsigned Size );
    virtual void Encipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
        unsigned* OutputSize );
    virtual void Decipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
        unsigned* OutputSize );

    // The names of a message type, at file offsets 0x25f920 and 0x25f900.
    void GetTypeName( unsigned char OfType, char* Name );
    void GetServiceTypeName( unsigned short OfType, char* Name );

    unsigned char Sender;
    unsigned char Receiver;
    clDataList* Data;
};

// clGameMessage: a message from one player's game to another's.
class clGameMessage : public clMessage {
public:
    clGameMessage( UbiMessageKeys* InKeys, unsigned short InPlayer, unsigned char InType,
        unsigned char InPriority, const unsigned char* InBytes, unsigned InSize );
    clGameMessage( const clGameMessage& Other );
    clGameMessage( UbiMessageKeys* InKeys );
    virtual ~clGameMessage();

    virtual unsigned char* Encode( unsigned* Size );
    virtual void Format( clDataText& Output );
    virtual void Print();
    virtual bool Decode( const unsigned char* Bytes, unsigned Size );
    virtual void Encipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
        unsigned* OutputSize );
    virtual void Decipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
        unsigned* OutputSize );

    unsigned char* Bytes;
    unsigned Size;
    unsigned short Player;
};

// clGSEncryptMessage: a message to the services that is enciphered with another key.
class clGSEncryptMessage : public clGSMessage {
public:
    clGSEncryptMessage( UbiMessageKeys* InKeys, unsigned char InType, unsigned char InPriority,
        unsigned char InSender, unsigned char InReceiver, const clDataList* InData );
    clGSEncryptMessage( UbiMessageKeys* InKeys );
    virtual ~clGSEncryptMessage();

    virtual void Encipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
        unsigned* OutputSize );
    virtual void Decipher( const unsigned char* Bytes, unsigned Size, unsigned char* Output,
        unsigned* OutputSize );
};

#endif
