// versus_out_bunch_init.cpp -- FOutBunch::Init and FBitWriter::Reset (Versus 0x14a5e0, 0x14a6f0).
// Both expand the Win32 appMemzero of versus_app_memzero.h, which retail wrote in assembly.

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

enum { MAX_BUNCH_OVERHEAD_BITS = 0x51 };
enum { RELIABLE_BUFFER = 128 };

void *appMemcpy(void *Dest, const void *Src, INT Count);

#include "versus_app_memzero.h"

extern const TCHAR FArray_ProtectedCstorTag[]; // L"Farray::protectedcstor" (0x10c10944)

class FMalloc
{
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray(INT InNum, INT ElementSize)
        : ArrayNum(InNum)
        , ArrayMax(InNum)
    {
        if (ArrayMax == 0)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, FArray_ProtectedCstorTag);
    }
    void Empty(INT ElementSize, INT Slack);
};

template<class T> class TArray : public FArray
{
public:
    TArray(INT InNum)
        : FArray(InNum, sizeof(T))
    {
    }
    ~TArray();

    TArray &operator=(const TArray &Other)
    {
        if (this != &Other)
        {
            Empty(sizeof(T), Other.ArrayNum);
            appMemcpy(Data, Other.Data, sizeof(T) * Other.ArrayNum);
            ArrayNum = Other.ArrayNum;
        }
        return *this;
    }

    T &operator()(INT i)
    {
        return ((T *)Data)[i];
    }
};

class FName;
class UObject;
class UClass;
class FLazyLoader;

class FArchive
{
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void SerializeBits(void *V, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD InNum, DWORD InMax);
    virtual FArchive &operator<<(FName &N);
    virtual FArchive &operator<<(UObject *&Res);
    virtual INT MapName(FName *Name);
    virtual INT MapObject(UObject *Object);
    virtual INT Tell();
    virtual INT TotalSize();
    virtual UBOOL AtEnd();
    virtual void Seek(INT InPos);
    virtual void AttachLazyLoader(FLazyLoader *LazyLoader);
    virtual void DetachLazyLoader(FLazyLoader *LazyLoader);
    virtual void Precache(INT HintCount);
    virtual void VirtualSlot17();
    virtual UBOOL Close();
    virtual void Flush();

    BYTE unk_04[0x28];
    UBOOL ArIsError;    // 0x2c
    BYTE unk_30[0x10];
};

class UObject
{
public:
    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    BYTE unk_04[0x24];

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UPackageMap : public UObject
{
public:
    virtual UBOOL CanSerializeObject(UObject *Obj);
    virtual UBOOL SerializeObject(FArchive &Ar, UClass *Class, UObject *&Obj);
    virtual UBOOL SerializeName(FArchive &Ar, FName &Name);
};

class UNetConnection
{
public:
    BYTE unk_00[0xb4];
    UPackageMap *PackageMap; // 0xb4
    BYTE unk_b8[0x08];
    INT MaxPacket;           // 0xc0
};

class UChannel : public UObject
{
public:
    UNetConnection *Connection; // 0x28
    INT ChIndex;                // 0x2c
    BYTE unk_30[0x08];
    INT NumOutRec;              // 0x38
    BYTE unk_3c[0x18];
    _WORD ChType;               // 0x54
};

class FBitWriter : public FArchive
{
public:
    TArray<BYTE> Buffer;    // 0x40
    _WORD Num;              // 0x4c
    _WORD Max;              // 0x4e

    FBitWriter(INT InMaxBits);
    void Reset(INT InMaxBits);
    void SetOverflowed() { ArIsError = 1; }
    void Reset()
    {
        Num = 0;
        ArIsError = 0;
        appMemzero(&Buffer(0), (Max + 7) / 8);
    }
};

class FOutBunch : public FBitWriter
{
public:
    BYTE unk_50[0x04];
    UChannel *Channel;      // 0x54
    BYTE unk_58[0x08];
    INT ChIndex;            // 0x60
    INT ChType;             // 0x64
    BYTE unk_68[0x08];
    BYTE bOpen;             // 0x70
    BYTE bClose;            // 0x71
    BYTE bReliable;         // 0x72
    BYTE unk_73;

    FOutBunch(UChannel *InChannel, UBOOL bInClose);
    void Init(UChannel *InChannel, BYTE bInClose, BYTE bInReliable);
    FArchive &operator<<(FName &N);
    FArchive &operator<<(UObject *&Object);
};

// FBitWriter::Reset -- reallocates the buffer for InMaxBits bits and clears it.
void FBitWriter::Reset(INT InMaxBits)
{
    Max = (_WORD)InMaxBits;
    Buffer = TArray<BYTE>((InMaxBits + 7) / 8);
    Reset();
}

// FOutBunch::Init -- empties a bunch and binds it to a channel, growing the buffer when needed.
void FOutBunch::Init(UChannel *InChannel, BYTE bInClose, BYTE bInReliable)
{
    INT MaxBits = InChannel->Connection->MaxPacket - MAX_BUNCH_OVERHEAD_BITS;
    if (Max < MaxBits)
    {
        Reset(MaxBits);
    }
    else
    {
        Reset();
    }
    Channel = InChannel;
    ChIndex = InChannel->ChIndex;
    ChType = InChannel->ChType;
    bOpen = 0;
    bClose = bInClose;
    bReliable = bInReliable;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_14a5e0(FOutBunch *B, UChannel *C, BYTE bClose, BYTE bReliable)
{
    B->Init(C, bClose, bReliable);
}

void Driver_14a6f0(FBitWriter *W, INT MaxBits)
{
    Escape(&GMalloc);
    W->Reset(MaxBits);
}
