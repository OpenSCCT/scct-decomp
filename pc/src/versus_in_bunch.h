// versus_in_bunch.h -- incoming bunches and the channel that receives them
#ifndef VERSUS_IN_BUNCH_H
#define VERSUS_IN_BUNCH_H

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

class FArchive {
public:
    FArchive(const FArchive &Other);
    virtual ~FArchive() {}
    virtual void Serialize(void *V, INT Length);
    virtual void SerializeBits(void *V, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);

    INT ArVer;              // 0x04
    INT ArNetVer;
    INT ArLicenseeVer;
    INT ArIsLoading;        // 0x10
    INT ArIsSaving;
    INT ArIsTrans;
    INT ArIsPersistent;
    INT ArForEdit;          // 0x20
    INT ArForClient;
    INT ArForServer;
    INT ArIsError;          // 0x2c
    INT ArIsCriticalError;
    INT unk_34;
    INT unk_38;
    INT unk_3c;
};

class FArray {
public:
    FArray(INT InNum, INT ElementSize);
    ~FArray();

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray(const TArray &Other);
    ~TArray();
};

class FBitReader : public FArchive {
public:
    FBitReader(const FBitReader &Other);

    TArray<BYTE> Buffer;    // 0x40
    _WORD        Num;       // 0x4c
    _WORD        Pos;       // 0x4e
};

// One incoming bunch of a channel.
class FInBunch : public FBitReader {
public:
    FInBunch(const FInBunch &Other);

    FInBunch            *Next;          // 0x50
    class UNetConnection *Connection;
    INT                  ChIndex;
    INT                  ChType;
    INT                  ChSequence;    // 0x60
    INT                  PacketId;      // 0x64
    BYTE                 bOpen;         // 0x68
    BYTE                 bClose;
    BYTE                 bReliable;
};

class UNetConnection {
public:
    BYTE unk_00[0x1ee8];
    INT  InReliable[1]; // 0x1ee8, by channel; the length is not established
};

#define SLOT(n) virtual void VirtualSlot##n();

class UChannel {
public:
    SLOT(0) SLOT(1) SLOT(2)
    virtual ~UChannel();
    SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24)
    virtual void ReceivedBunch(FInBunch &Bunch); // slot 25

    void ReceivedRawBunch(FInBunch &Bunch);
    UBOOL ReceivedSequencedBunch(FInBunch &Bunch);

    BYTE            unk_04[0x24];
    UNetConnection *Connection;      // 0x28
    INT             ChIndex;         // 0x2c
    INT             OpenPacketId;    // 0x30
    INT             NumInRec;        // 0x34
    INT             NumOutRec;       // 0x38
    INT             unk_3c;
    FInBunch       *InRec;           // 0x40
    class FOutBunch *OutRec;         // 0x44
    BYTE            unk_48[0xc];
    _WORD           ChType;          // 0x54
    BYTE            OpenTemporary : 1; // 0x56
    BYTE            OpenedLocally : 1;
    BYTE            Broken : 1;
    BYTE            bTornOff : 1;
    BYTE            OpenAcked : 1;
    BYTE            Closing : 1;
};
#undef SLOT

#endif
