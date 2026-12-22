// versus_remote_function.h -- what an actor uses to send a script function call over the network
//
// Offsets and vtable slots come from the retail code at 0x129530-0x129aa2; the members of actors,
// controllers and level information carry the names the retail script packages record. Virtual
// functions are numbered where the retail code does not show what they do.
#ifndef VERSUS_REMOTE_FUNCTION_H
#define VERSUS_REMOTE_FUNCTION_H

#include "versus_build.h"
#include "versus_archive.h"
#include "versus_malloc.h"
#include "versus_app_memzero.h"

class UClass;
class UStruct;
class UFunction;
class UProperty;
class UPackageMap;
class UNetConnection;
class UChannel;
class UActorChannel;
class AActor;
class ULevel;
struct FFrame;

#define RESULT_DECL void *const Result
typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

enum { INDEX_NONE = -1 };

void appMemcpy(void *Dest, const void *Src, INT Count);

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT  Add(INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
    void Remove(INT Index, INT Count, INT ElementSize);
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    ~TArray();
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
};

// The connections a server has; the array owns its memory.
template <> class TArray<UNetConnection *> : public FArray {
public:
    TArray() {}
    ~TArray();
    TArray &operator=(const TArray &Other);
    UNetConnection *&operator()(INT Index) { return ((UNetConnection **)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT AddItem(UNetConnection *const &Item);
};

extern BYTE GShift[8];

// An archive that packs values of any width in bits into a buffer.
class FBitWriter : public FArchive {
public:
    FBitWriter(INT InMaxBits);
    virtual void Serialize(void *Data, INT Count);
    virtual void SerializeBits(void *Data, INT CountBits);
    virtual void SerializeInt(DWORD &Value, DWORD MaxValue);
    void WriteInt(DWORD Value, DWORD MaxValue);
    void WriteBit(BYTE Bit)
    {
        if (Num < Max) {
            if (Bit)
                Buffer(Num >> 3) |= GShift[Num & 7];
            Num++;
        } else {
            ArIsError = 1;
        }
    }
    UBOOL IsError() const { return ArIsError; }
    _WORD GetNumBytes() const { return (Num + 7) >> 3; }

    TArray<BYTE> Buffer;
    _WORD        Num;
    _WORD        Max;
};

class UObject {
public:
    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual UBOOL ProcessRemoteFunction(UFunction *Function, void *Parms, FFrame *Stack);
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

    INT     Index;
    BYTE    unk_8[0x24 - 0x8];
    UClass *Class;

    UClass *GetClass() const { return Class; }
};

class UField : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual UClass *GetOwnerClass();
    virtual INT GetPropertiesSize();

    UField *SuperField;
    UField *Next;
};

enum { CPF_Param = 0x80, CPF_ReturnParam = 0x400 };

class UProperty : public UField {
public:
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void VirtualSlot30();
    virtual void NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;

    BYTE  unk_30[0x34 - 0x30];
    DWORD PropertyFlags;
    BYTE  unk_38[0x3c - 0x38];
    INT   Offset;
};

class UStruct : public UField {
public:
    virtual UStruct *GetInheritanceSuper();

    UField *Children;
    BYTE    unk_34[0x3c - 0x34];
    BYTE   *Script;
    BYTE    unk_40[0x68 - 0x40];
};

// How a function runs. The names of all but the second are invented.
enum {
    FUNC_LocalCopy = 0x500,         // either bit: the function also runs where it is called
    FUNC_Net = 0x40,                // it is replicated
    FUNC_Reliable = 0x80,           // its call is sent again until it arrives
    FUNC_NoObject = 0x2000,         // it is called without an object
    FUNC_AllClients = 0x1000000     // the server sends its call to every client
};

class UFunction : public UStruct {
public:
    UFunction *GetSuperFunction() const { return static_cast<UFunction *>(SuperField); }

    DWORD FunctionFlags;
    BYTE  unk_6c[0x72 - 0x6c];
    _WORD RepOffset;                // of the replication condition in the script of its class
    _WORD ParmsSize;
};

enum { CLASS_IsAUProperty = 0x8000, CLASS_IsAUBoolProperty = 0x20000 };

class UClass : public UStruct {
public:
    BYTE  unk_68[0x88 - 0x68];
    DWORD ClassFlags;
};

// A sink for text.
class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
};

// The state of one executing script function.
struct FFrame : public FOutputDevice {
    UStruct *Node;                  // the function or class whose code runs
    UObject *Object;                // the object it runs on
    BYTE    *Code;                  // next bytecode to read
    BYTE    *Locals;

    FFrame(UObject *InObject, UStruct *InNode, INT CodeOffset, void *InLocals)
        : Node(InNode), Object(InObject), Code(&InNode->Script[CodeOffset]),
          Locals((BYTE *)InLocals)
    {
    }
    virtual void Serialize(const TCHAR *Text, INT Event);
    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

// Walks the fields of class T in a structure and the structures it inherits from.
template <class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator*() { return static_cast<T *>(Field); }
    T *operator->() { return static_cast<T *>(Field); }
    void IterateToNext();

protected:
    UStruct *Struct;
    UField  *Field;
};

// The number under which a class sends one of its fields.
struct FFieldNetCache {
    UObject *Field;
    short    FieldNetIndex;
};

inline DWORD GetTypeHash(const UObject *Object) { return Object ? Object->Index : 0; }

// Finds the entry of a field by the field.
struct FFieldNetMap {
    struct FPair {
        INT             HashNext;
        UObject        *Key;
        FFieldNetCache *Value;
    };
    FFieldNetCache *FindRef(UObject *Key) const
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != INDEX_NONE;) {
            FPair *Pair = &Pairs[i];
            if (Pair->Key == Key)
                return Pair->Value;
            i = Pair->HashNext;
        }
        return 0;
    }

    FPair *Pairs;
    INT    PairNum;
    INT    PairMax;
    INT   *Hash;
    INT    HashCount;
};

// The fields a class replicates. Its layout is that of the two functions of 0xe1b50 and 0xe1be0.
class FClassNetCache {
public:
    FFieldNetCache *GetFromField(UObject *Field);
    INT GetMaxIndex() const { return FieldsBase + FieldCount; }

    short           FieldsBase;
    FClassNetCache *Super;
    BYTE            unk_8[0x10 - 0x8];
    INT             FieldCount;
    BYTE            unk_14[0x18 - 0x14];
    FFieldNetMap    FieldMap;
};

class UPackageMap : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual INT ObjectToIndex(UObject *Object);
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual FClassNetCache *GetClassNetCache(UClass *Class);
};

enum EChannelType { CHTYPE_None, CHTYPE_Control, CHTYPE_Actor };

// What is sent on a channel in one piece.
class FOutBunch : public FBitWriter {
public:
    FOutBunch() : FBitWriter(0) {}
    void Init(UChannel *InChannel, BYTE bInClose, BYTE bInReliable);

    BYTE unk_50[0x72 - 0x50];
    BYTE bReliable;
    BYTE unk_73;
};

class UChannel : public UObject {
public:
    INT SendBunch(FOutBunch *Bunch, UBOOL Merge);

    UNetConnection *Connection;
    INT             ChIndex;
    INT             OpenPacketId;       // the packet that opened the channel, if any
};

class UActorChannel : public UChannel {
public:
    void SetChannelActor(AActor *InActor);
    void ReplicateActor();
};

class UNetDriver : public UObject {
public:
    BYTE                     unk_28[0x2c - 0x28];
    TArray<UNetConnection *> ClientConnections;
    UNetConnection          *ServerConnection;
    BYTE                     unk_3c[0x8c - 0x3c];
    INT                      QueuedBytes;
};

class UPlayer : public UObject {
};

class UNetConnection : public UPlayer {
public:
    // Whether the driver can take another packet; Saturate makes it full.
    UBOOL IsNetReady(UBOOL Saturate)
    {
        if (Saturate)
            Driver->QueuedBytes = -Out.GetNumBytes();
        return Driver->QueuedBytes + Out.GetNumBytes() <= 0;
    }
    UChannel *CreateChannel(EChannelType Type, UBOOL bOpenedLocally, INT ChannelIndex);

    BYTE         unk_28[0x68 - 0x28];
    UNetDriver  *Driver;
    BYTE         unk_6c[0xb4 - 0x6c];
    UPackageMap *PackageMap;
    BYTE         unk_b8[0x23c - 0xb8];
    FBitWriter   Out;
};

// Retail emits each copy on its own and calls it.
template <class T> T *Cast(UObject *Object);

enum { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };
enum { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };

class ALevelInfo;

class APlayerController;

class AActor : public UObject {
public:
    virtual UBOOL ProcessRemoteFunction(UFunction *Function, void *Parms, FFrame *Stack);

    APlayerController *GetTopOwner();                           // name invented
    UActorChannel *FindChannel(UNetConnection *Connection);     // name invented
    ULevel *GetLevel() const { return XLevel; }

    BYTE        unk_28[0x104 - 0x28];
    AActor     *Owner;
    BYTE        unk_108[0x1a0 - 0x108];
    ALevelInfo *Level;
    ULevel     *XLevel;
    BYTE        unk_1a8[0x2de - 0x1a8];
    BYTE        Role;
    BYTE        unk_2df[0x2e8 - 0x2df];
    DWORD       bMustInitNetChannels : 1;
    DWORD       unk_2e8 : 14;
    DWORD       bDeleteMe : 1;
    BYTE        unk_2ec[0x2f4 - 0x2ec];
    DWORD       unk_2f4 : 16;
    DWORD       bIsAPlayerController : 1;
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f8[0x4a8 - 0x2f8];
    BYTE NetMode;
};

class APlayerController : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE     unk_2f8[0x4a4 - 0x2f8];
    UPlayer *Player;
};

// The player controller that owns the actor, 0xe1c10. Retail emits it on its own and calls it.
__declspec(noinline) inline APlayerController *AActor::GetTopOwner()
{
    AActor *Top = this;
    while (Top->Owner)
        Top = Top->Owner;
    if (Top->bIsAPlayerController)
        for (UStruct *Type = Top->Class; Type; Type = static_cast<UStruct *>(Type->SuperField))
            if (Type == &APlayerController::PrivateStaticClass)
                return static_cast<APlayerController *>(Top);
    return 0;
}

class ULevel : public UObject {
public:
    BYTE        unk_28[0xec - 0x28];
    UNetDriver *NetDriver;
};

#endif
