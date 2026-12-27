// bunch.h -- packets as streams of bits: the writer, the reader and the bunches
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// SerializeBits, SerializeInt, WriteInt, WriteBit, SetOverflowed, GetNumBytes, ReadBit, ReadInt.
#ifndef VERSUS_NET_BUNCH_H
#define VERSUS_NET_BUNCH_H

#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/app_memzero.h"

class UChannel;
class UNetConnection;

extern BYTE GShift[8];      // 1 << n

#pragma pack(push, 4)

// Packs fields of any bit width into a buffer. 0x50 bytes.
class FBitWriter : public FArchive {
public:
    FBitWriter(INT InMaxBits);
    FBitWriter &operator=(const FBitWriter &Other);
    virtual void Serialize(void *Data, INT Count);
    virtual void SerializeBits(void *Data, INT CountBits);
    virtual void SerializeInt(DWORD &Value, DWORD MaxValue);

    void Reset(INT InMaxBits);                                  // 0x14a6f0
    void WriteInt(DWORD Value, DWORD MaxValue);
    void WriteBit(BYTE In)
    {
        if (Num < Max) {
            if (In)
                Buffer(Num >> 3) |= GShift[Num & 7];
            ++Num;
        } else {
            ArIsError = 1;
        }
    }
    void Reset()
    {
        Num = 0;
        ArIsError = 0;
        appMemzero(&Buffer(0), (Max + 7) / 8);
    }
    void SetOverflowed() { ArIsError = 1; }

    BYTE *GetData() { return &Buffer(0); }
    _WORD GetNumBits() const { return Num; }
    _WORD GetNumBytes() const { return (Num + 7) >> 3; }

    TArray<BYTE> Buffer;                // 0x40
    _WORD Num;                          // 0x4c, in bits
    _WORD Max;                          // 0x4e, in bits
};

// A position in a bit writer to return to.
class FBitWriterMark {
public:
    FBitWriterMark() : Num(0) {}
    FBitWriterMark(FBitWriter &Writer) : Overflowed(Writer.ArIsError), Num(Writer.Num) {}
    _WORD GetNumBits() const { return Num; }
    void Pop(FBitWriter &Writer);

    UBOOL Overflowed;
    _WORD Num;
};

// Reads what a bit writer packed. 0x50 bytes.
class FBitReader : public FArchive {
public:
    FBitReader(BYTE *Src = 0, INT CountBits = 0);
    FBitReader(const FBitReader &Other);
    ~FBitReader();
    virtual void Serialize(void *Data, INT Count);
    virtual void SerializeBits(void *Data, INT CountBits);
    virtual void SerializeInt(DWORD &Value, DWORD MaxValue);

    void SetData(FBitReader &Src, INT CountBits);
    BYTE ReadBit();
    DWORD ReadInt(DWORD MaxValue)
    {
        DWORD Value = 0;
        SerializeInt(Value, MaxValue);
        return Value;
    }

    TArray<BYTE> Buffer;                // 0x40
    _WORD Num;                          // 0x4c, in bits
    _WORD Pos;                          // 0x4e, in bits
};

// One incoming bunch of a channel. 0x6c bytes.
class FInBunch : public FBitReader {
public:
    FInBunch(UNetConnection *InConnection) : Next(0), Connection(InConnection)
    {
        MaxTextLength = 10000;
    }
    FInBunch(const FInBunch &Other);
    virtual FArchive &operator<<(FName &Name);                  // 0x14a560
    virtual FArchive &operator<<(UObject *&Object);             // 0x14a530

    FInBunch *Next;                     // 0x50
    UNetConnection *Connection;
    INT ChIndex;                        // 0x58
    INT ChType;
    INT ChSequence;                     // 0x60
    INT PacketId;
    BYTE bOpen;                         // 0x68
    BYTE bClose;
    BYTE bReliable;
};

// One outgoing bunch of a channel. 0x74 bytes.
class FOutBunch : public FBitWriter {
public:
    FOutBunch() : FBitWriter(0) {}
    FOutBunch(UChannel *InChannel, UBOOL bInClose);
    void Init(UChannel *InChannel, BYTE bInClose, BYTE bInReliable);     // the name is invented
    virtual FArchive &operator<<(FName &Name);                  // 0x14a6a0
    virtual FArchive &operator<<(UObject *&Object);             // 0x14a6c0

    FOutBunch *Next;                    // 0x50
    UChannel *Channel;
    DOUBLE Time;                        // 0x58
    INT ChIndex;                        // 0x60
    INT ChType;
    INT ChSequence;                     // 0x68
    INT PacketId;
    BYTE bOpen;                         // 0x70
    BYTE bClose;
    BYTE bReliable;
    BYTE ReceivedAck;
};

#pragma pack(pop)

#endif // VERSUS_NET_BUNCH_H
