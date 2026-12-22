// versus_actor_channel.h -- actor channels: the network side of one replicated actor
//
// Offsets come from the code of the channel functions. Member names that the script packages do
// not record are descriptive.
#ifndef VERSUS_ACTOR_CHANNEL_H
#define VERSUS_ACTOR_CHANNEL_H

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef short SWORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;
typedef double DOUBLE;
typedef DWORD UBOOL;

#define SLOT(n) virtual void VirtualSlot##n();

enum EName { NAME_None = 0, NAME_Role = 596, NAME_RemoteRole = 597, NAME_ReadyOnClient = 2522,
       NAME_TornOff = 2547, NAME_PostNetBeginPlay = 2622 };
enum ENetRole { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy,
                ROLE_Authority };
enum ENetMode { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };
enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open };

class UObject;
class UClass;
class UFunction;
class UProperty;
class UActorChannel;
class UNetConnection;
class ULevel;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];       // indexed by bytecode token

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FOutputDevice {
public:
    void Logf(const TCHAR *Format, ...);
};
extern FOutputDevice *GWarn;

struct FName {
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
};

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    INT  Add(INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Empty(INT Slack = 0)
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        FArray::Empty(sizeof(T), Slack);
    }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    INT AddUniqueItem(const T &Item);
};

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void SerializeBits(void *V, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD InNum, DWORD InMax);
    virtual FArchive &operator<<(FName &N);         // +0x1c: overloads go in backwards
    virtual FArchive &operator<<(UObject *&Object); // +0x18

    INT   ArVer;
    INT   ArNetVer;
    INT   ArLicenseeVer;
    UBOOL ArIsLoading;
    BYTE  unk_14[0x18];
    UBOOL ArIsError;            // 0x2c
    BYTE  unk_30[0x10];

    UBOOL IsLoading() const { return ArIsLoading; }
    UBOOL IsError() const { return ArIsError; }
};

class FBitWriter : public FArchive {
public:
    FBitWriter(INT InMaxBits);
    void WriteInt(DWORD Value, DWORD MaxValue);

    TArray<BYTE> Buffer;        // 0x40
    _WORD        Num;           // 0x4c
    _WORD        Max;

    _WORD GetNumBits() const { return Num; }
};

// A position in a bit writer to return to.
class FBitWriterMark {
public:
    FBitWriterMark(FBitWriter &Writer) : Overflowed(Writer.ArIsError), Num(Writer.Num) {}
    void Pop(FBitWriter &Writer);

    UBOOL Overflowed;
    _WORD Num;
};

extern BYTE GShift[8];

class FBitReader : public FArchive {
public:
    TArray<BYTE> Buffer;        // 0x40
    _WORD        Num;           // 0x4c
    _WORD        Pos;

    BYTE ReadBit()
    {
        BYTE Bit = 0;
        if (Pos < Num) {
            if (Buffer(Pos >> 3) & GShift[Pos & 7])
                Bit = 1;
            ++Pos;
        } else {
            ArIsError = 1;
        }
        return Bit;
    }
    DWORD ReadInt(DWORD Max)
    {
        DWORD Value = 0;
        SerializeInt(Value, Max);
        return Value;
    }
};

// One incoming bunch of a channel.
class FInBunch : public FBitReader {
public:
    BYTE unk_50[0x14];
    INT  PacketId;              // 0x64
    BYTE bOpen;
    BYTE bClose;
    BYTE bReliable;
};

// One outgoing bunch of a channel.
class FOutBunch : public FBitWriter {
public:
    FOutBunch() : FBitWriter(0) {}
    ~FOutBunch();
    void Init(class UChannel *InChannel, BYTE bInClose, BYTE bInReliable);

    BYTE unk_50[0x20];
    BYTE bOpen;                 // 0x70
    BYTE bClose;
    BYTE bReliable;
    BYTE ReceivedAck;
};

inline FArchive &operator<<(FArchive &Ar, BYTE &B)
{
    Ar.Serialize(&B, 1);
    return Ar;
}

// Core.Object: 0x28 bytes, 22 virtual functions
class UObject {
public:
    SLOT(0) SLOT(1) SLOT(2)
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21)

    INT                Index;
    BYTE               unk_08[0x4];
    struct FStateFrame *StateFrame;     // 0x0c
    BYTE               unk_10[0x10];
    FName              Name;            // 0x20
    UClass            *Class;           // 0x24

    UClass *GetClass() const { return Class; }
    FName GetFName() const { return Name; }
    UBOOL IsA(UClass *SomeBase) const;
    UFunction *FindFunction(FName InName);
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    static void InitProperties(BYTE *Data, INT DataCount, UClass *DefaultsClass, BYTE *Defaults,
                               INT DefaultsCount, UObject *DestObject, UObject *SuperObject);
};

class UField : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24)
    virtual class UStruct *GetOwnerClass();
    virtual INT GetPropertiesSize();

    UField *SuperField;         // 0x28
    UField *Next;               // 0x2c
};

enum { CPF_Param = 0x80, CPF_ReturnParm = 0x400, CPF_NeedCtorLink = 0x400000 };
enum { CASTCLASS_UProperty = 0x8000, CASTCLASS_UBoolProperty = 0x20000,
       CASTCLASS_UFunction = 0x80000 };                          // names invented

class UProperty : public UField {
public:
    SLOT(27) SLOT(28) SLOT(29) SLOT(30)
    virtual UBOOL NetSerializeItem(FArchive &Ar, class UPackageMap *Map, void *Data);
    SLOT(32) SLOT(33) SLOT(34)
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject = 0);
    SLOT(36)
    virtual void DestroyValue(void *Dest);

    SWORD      ArrayDim;            // 0x30
    SWORD      ElementSize;
    DWORD      PropertyFlags;       // 0x34
    BYTE       unk_38[0x4];
    INT        Offset;              // 0x3c
    BYTE       unk_40[0x4];
    UProperty *PropertyLinkNext;    // 0x44
    UProperty *ConstructorLinkNext; // 0x48
    BYTE       unk_4c[0xa];
    _WORD      RepIndex;            // 0x56
    DWORD      BitMask;             // 0x58, of a boolean property

    INT GetSize() const { return ArrayDim * ElementSize; }
};

class UStruct : public UField {
public:
    virtual UStruct *GetInheritanceSuper();
    UBOOL IsChildOf(const UStruct *SomeBase) const;

    UField         *Children;           // 0x30
    BYTE            unk_34[0x8];
    TArray<BYTE>    Script;             // 0x3c
    BYTE            unk_48[0x18];
    UProperty      *PropertyLink;       // 0x60
    UProperty      *ConstructorLink;    // 0x64
    BYTE            unk_68[0x8];

    UStruct *GetSuperStruct() const { return (UStruct *)SuperField; }
};

class UFunction : public UStruct {
public:
    _WORD unk_70;
    _WORD RepOffset;            // 0x72, of the replication condition in the class script
    _WORD ParmsSize;            // 0x74

    UFunction *GetSuperFunction() const { return (UFunction *)SuperField; }
};

// The state of one executing script function.
struct FFrame {
    FFrame(UObject *InObject, UStruct *InNode, INT CodeOffset, void *InLocals)
        : Node(InNode), Object(InObject), Code(&InNode->Script(CodeOffset)),
          Locals((BYTE *)InLocals) {}
    virtual void Serialize(const TCHAR *Text, DWORD Event);

    UStruct *Node;
    UObject *Object;
    BYTE    *Code;              // next bytecode to read
    BYTE    *Locals;

    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

struct FFieldHashEntry {
    UObject *Field;
    INT      Next;
};

// The fields of one structure by name.
struct FFieldHash {
    INT              HashCount;
    FFieldHashEntry *Entries;
};

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

class UState : public UStruct {
public:
    BYTE       unk_70[0x10];
    FFieldHash FieldHash;       // 0x80
};

struct FStateFrame : public FFrame {
    BYTE    unk_14[0x4];
    UState *StateNode;          // 0x18
};

// One replicated property or element of a class.
struct FRepRecord {
    UProperty *Property;
    INT        Index;
};

class UClass : public UState {
public:
    static UClass PrivateStaticClass;

    DWORD              ClassCastFlags;  // 0x88
    BYTE               unk_8c[0x8];
    TArray<FRepRecord> ClassReps;       // 0x94
    BYTE               unk_a0[0xc];
    TArray<BYTE>       Defaults;        // 0xac
};

// The object as a T if its class has the flags of T.
inline UProperty *CastToProperty(UObject *Object)
{
    return Object && (Object->GetClass()->ClassCastFlags & CASTCLASS_UProperty)
               ? (UProperty *)Object : 0;
}

inline UFunction *CastToFunction(UObject *Object)
{
    return Object && (Object->GetClass()->ClassCastFlags & CASTCLASS_UFunction)
               ? (UFunction *)Object : 0;
}

template <class T> T *Cast(UObject *Object);

// The function by its name, from the current state or else from the class.
// The field of an object, looked up in its state before its class.
inline UObject *FindObjectField(UObject *Object, FName InName)
{
    if (Object->StateFrame && Object->StateFrame->StateNode) {
        UObject *Field = FindFieldInHash(Object->StateFrame->StateNode,
                                         &Object->StateFrame->StateNode->FieldHash, InName);
        if (Field)
            return Field;
    }
    return FindFieldInHash(Object->Class, &Object->Class->FieldHash, InName);
}

inline UFunction *UObject::FindFunction(FName InName)
{
    return CastToFunction(FindObjectField(this, InName));
}

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase)
        return 1;
    for (UStruct *Test = Class; Test; Test = Test->GetSuperStruct())
        if (Test == SomeBase)
            return 1;
    return 0;
}

// Goes through the properties of a structure and of its parents.
class TPropertyIterator {
public:
    TPropertyIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() const { return Field != 0; }
    UProperty *operator*() const { return (UProperty *)Field; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    void IterateToNext();

private:
    UStruct *Struct;
    UField  *Field;
};

// The replicated fields of one class by network index. A chain runs to the parent classes.
struct FFieldNetCache {
    UField *Field;
    SWORD   FieldNetIndex;
};

// A hash from a field to its entry in the cache.
struct FFieldNetPair {
    INT             HashNext;
    UObject        *Key;
    FFieldNetCache *Value;
};

struct FFieldNetHash {
    FFieldNetPair *Pairs;
    INT            PairNum;
    INT            PairMax;
    INT           *Hash;
    INT            HashCount;

    FFieldNetCache *FindRef(UObject *Key)
    {
        for (INT i = Hash[(Key ? Key->Index : 0) & (HashCount - 1)]; i != -1;) {
            FFieldNetPair *Pair = &Pairs[i];
            if (Pair->Key == Key)
                return Pair->Value;
            i = Pair->HashNext;
        }
        return 0;
    }
};

class FClassNetCache {
public:
    SWORD                  FieldsBase;
    FClassNetCache        *Super;
    UClass                *Class;
    TArray<FFieldNetCache> Fields;         // 0x0c

    FFieldNetHash          Map;            // 0x18, finds a field's entry
    FFieldNetCache *GetFromField(UObject *Field);
    INT GetMaxIndex() const { return Fields.Num() + FieldsBase; }
    FFieldNetCache *GetFromIndex(INT Index)
    {
        for (FClassNetCache *Cache = this; Cache; Cache = Cache->Super)
            if (Index >= Cache->FieldsBase && Index < Cache->FieldsBase + Cache->Fields.Num())
                return &Cache->Fields(Index - Cache->FieldsBase);
        return 0;
    }
};

class UPackageMap : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24)
    virtual INT ObjectToIndex(UObject *Object);
    SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    virtual FClassNetCache *GetClassNetCache(UClass *Class);
};

// The channel an actor has on one connection.
struct FActorNetChannel {
    UNetConnection *ActorConnection;
    UActorChannel  *NetChannel;
};

class ALevelInfo : public UObject {
public:
    BYTE unk_28[0x4a8 - 0x28];
    BYTE NetMode;               // 0x4a8
};

class UPlayer;
class APlayerController;

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;

    SLOT(22)
    virtual INT *GetOptimizedRepList(BYTE *Recent, struct FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33)
    SLOT(34)
    virtual void PreNetReceive(void *Saved);        // the actor's state before and after
    virtual void PostNetReceive(void *Saved);

    BYTE             unk_28[0x80 - 0x28];
    FVector          Location;              // 0x80
    BYTE             unk_8c[0xe0 - 0x8c];
    FRotator         Rotation;              // 0xe0
    BYTE             unk_ec[0x18];
    AActor          *Owner;                 // 0x104
    BYTE             unk_108[0x4];
    FActorNetChannel ActorNetChannels[4];   // 0x10c
    BYTE             unk_12c[0x194 - 0x12c];
    AActor          *Instigator;            // 0x194
    BYTE             unk_198[0x8];
    ALevelInfo      *Level;                 // 0x1a0
    ULevel          *XLevel;
    BYTE             unk_1a8[0x2dd - 0x1a8];
    BYTE             RemoteRole;            // 0x2dd
    BYTE             Role;
    BYTE             unk_2df[0x9];
    DWORD            bMustInitNetChannels : 1; // 0x2e8
    DWORD            unk_2e8_1 : 10;
    DWORD            bStatic : 1;
    DWORD            unk_2e8_12 : 2;
    DWORD            bNoDelete : 1;
    DWORD            unk_2e8_15 : 17;
    DWORD            bNetTemporary : 1;     // 0x2ec
    DWORD            bOnlyRelevantToOwner : 1;
    DWORD            bNetDirty : 1;
    DWORD            unk_2ec_3 : 5;
    DWORD            bTearOff : 1;
    DWORD            unk_2ec_9 : 2;
    DWORD            bNetInitialRotation : 1;
    DWORD            unk_2ec_12 : 20;
    DWORD            unk_2f0 : 31;
    DWORD            bNetInitial : 1;
    DWORD            bNetOwner : 1;         // 0x2f4
    DWORD            unk_2f4_1 : 15;
    DWORD            bIsAPlayerController : 1;
    DWORD            unk_2f4_17 : 15;

    void SetPair(UNetConnection *Connection, UActorChannel *Channel);
    void ClearPair(UNetConnection *Connection);
    APlayerController *GetTopPlayerOwner();
    void eventPostNetBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(NAME_PostNetBeginPlay), 0);
    }
    void eventTornOff() { ProcessEvent(FindFunctionChecked(NAME_TornOff), 0); }
};

class APlayerController : public AActor {
public:
    static UClass PrivateStaticClass;
    void eventReadyOnClient();

    BYTE     unk_2f8[0x4a4 - 0x2f8];
    UPlayer *Player;            // 0x4a4
};

// The actor as a player controller, zero if it is none.
inline APlayerController *CastToPlayerController(AActor *Actor)
{
    if (Actor->bIsAPlayerController)
        for (UStruct *C = Actor->Class; C; C = C->GetSuperStruct())
            if (C == &APlayerController::PrivateStaticClass)
                return (APlayerController *)Actor;
    return 0;
}

// The player controller that owns the actor in the end, zero if there is none.
inline APlayerController *AActor::GetTopPlayerOwner()
{
    AActor *Test = this;
    while (Test->Owner)
        Test = Test->Owner;
    return CastToPlayerController(Test);
}

class ULevel : public UObject {
public:
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, class APawn *Instigator);
};

#pragma pack(push, 4)
class UNetDriver : public UObject {
public:
    BYTE            unk_28[0x10];
    UNetConnection *ServerConnection;   // 0x38
    BYTE            unk_3c[0x8];
    DOUBLE          Time;               // 0x44
    BYTE            unk_4c[0x78 - 0x4c];
    UProperty      *RoleProperty;       // 0x78
    UProperty      *RemoteRoleProperty;
};
#pragma pack(pop)

class UPlayer : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
};

class UViewport : public UPlayer {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UNetConnection : public UPlayer {
public:
    virtual void HandleClientPlayer(APlayerController *Controller);

    BYTE             unk_28[0x68 - 0x28];
    UNetDriver      *Driver;            // 0x68
    EConnectionState State;
    BYTE             unk_70[0xb4 - 0x70];
    UPackageMap     *PackageMap;        // 0xb4
    BYTE             unk_b8[0x2708 - 0xb8];
    TArray<AActor *> SentTemporaries;   // 0x2708
};

// The packets that last carried a property.
struct FPropertyRetirement {
    INT  InPacketId;
    INT  OutPacketId;
    BYTE Reliable;

    FPropertyRetirement() : InPacketId(-1), OutPacketId(-1) {}
};

#pragma pack(push, 4)
class UChannel : public UObject {
public:
    INT SendBunch(FOutBunch *Bunch, UBOOL Merge);

    UNetConnection *Connection; // 0x28
    INT             ChIndex;
    INT             OpenPacketId;   // 0x30
    BYTE            unk_34[0x54 - 0x34];
    _WORD           ChType;         // 0x54
    _WORD           OpenTemporary : 1;  // 0x56
    _WORD           OpenedLocally : 1;
    _WORD           Broken : 1;
    _WORD           bTornOff : 1;
    _WORD           OpenAcked : 1;
    _WORD           Closing : 1;
};

class UActorChannel : public UChannel {
public:
    void SetChannelActor(AActor *InActor);
    void ReceivedBunch(FInBunch &Bunch);
    void ReplicateActor();

    ULevel                     *Level;              // 0x58
    AActor                     *Actor;
    FClassNetCache             *ActorClassCache;    // 0x60
    BYTE                        unk_64[0x8];
    DOUBLE                      LastUpdateTime;     // 0x6c
    BYTE                        unk_74[0x8];
    BYTE                        bSpawnAcked;        // 0x7c
    BYTE                        bActorMustStayDirty;
    BYTE                        bActorStillInitial; // guess: set while initial values are left
    BYTE                        bResendInitial;     // guess
    TArray<INT>                 Dirty;              // 0x80
    TArray<BYTE>                Recent;             // 0x8c, the values last sent or received
    TArray<FPropertyRetirement> Retirement;         // 0x98
};
#pragma pack(pop)

void SerializeCompressedVector(FArchive &Ar, FVector &V);
void SerializeCompressedRotator(FArchive &Ar, FRotator &R);
void SerializeInitialMovement(FArchive &Ar, UActorChannel *Channel, FVector &Location,
                              FRotator &Rotation, UBOOL bRotation);

#endif
