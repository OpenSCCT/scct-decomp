// versus_net_connection_default.cpp -- UNetConnection as the class table builds it, without a driver
//
// Offsets are those of versus_net_connection_types.h, which has the other constructor.
#include "versus_viewport_classes.h"

typedef unsigned short _WORD;

class FArchive {
public:
    virtual ~FArchive() {}

    BYTE unk_4[0x40 - 0x4];
};

#pragma pack(push, 4)
// An archive that packs fields of any bit width into a buffer.
class FBitWriter : public FArchive {
public:
    FBitWriter(INT InMaxBits);                              // RVA 0x2207b0

    TArray<BYTE> Buffer;                // +0x40
    _WORD Num;
    _WORD Max;
};

// A position in a bit writer to return to.
class FBitWriterMark {
public:
    FBitWriterMark() : Num(0) {}

    UBOOL Overflowed;
    _WORD Num;
};

// One outgoing bunch of a channel.
class FOutBunch : public FBitWriter {
public:
    FOutBunch() : FBitWriter(0) {}

    BYTE unk_50[0x74 - 0x50];
};

// A game address: protocol, host, port, map and options.
class FURL {
public:
    FURL(const TCHAR *Filename = 0);                        // RVA 0x133490
    ~FURL();

    BYTE unk_0[0x44];
};

class UNetConnection : public UPlayer {
public:
    UNetConnection();
    virtual ~UNetConnection();
    virtual void ReadInput(FLOAT DeltaSeconds);
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    BYTE unk_68[0x70 - 0x68];
    FURL URL;                           // +0x70
    BYTE unk_b4[0xd8 - 0xb4];
    FString RequestURL;                 // +0xd8
    BYTE unk_e4[0x104 - 0xe4];
    FBitWriterMark LastStart;           // +0x104
    FBitWriterMark LastEnd;
    BYTE unk_114[0x120 - 0x114];
    FOutBunch LastOut;                  // +0x120
    BYTE unk_194[0x23c - 0x194];
    FBitWriter Out;                     // +0x23c
    FBitWriter SendBunchHeader;         // +0x28c
    BYTE unk_2dc[0x26e4 - 0x2dc];
    TArray<INT> QueuedAcks;             // +0x26e4
    TArray<INT> ResendAcks;
    TArray<class UChannel *> OpenChannels;
    TArray<class AActor *> SentTemporaries;
    BYTE unk_2714[0x49e0 - 0x2714];
};
#pragma pack(pop)

// UNetConnection::UNetConnection
UNetConnection::UNetConnection() : RequestURL(E_NoInit), Out(0), SendBunchHeader(64) {}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_NetConnection(void *Storage)
{
    Escape(new (Storage) UNetConnection);
}
