// versus_net_connection_types.h -- one end of a network game: the connection, its driver, its
// channels and the bunches they exchange
//
// Offsets come from the retail code at 0x10c760-0x10eef6. Class names are the engine's own
// registrations; member names follow the role the code gives each of them.
#ifndef VERSUS_NET_CONNECTION_TYPES_H
#define VERSUS_NET_CONNECTION_TYPES_H

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef short SWORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;

#include "versus_app_memzero.h"

enum { INDEX_NONE = -1 };
enum ENoInit { E_NoInit };

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *S, const TCHAR *Find);
extern "C" __declspec(dllimport) int __cdecl rand(void);

inline void *operator new(unsigned int, void *Mem) { return Mem; }

double appSeconds();
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
BYTE appCeilLogTwo(DWORD Arg);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(ENoInit) {}
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(ENoInit) : FArray(E_NoInit) {}
    TArray(const TArray &Other);
    ~TArray();
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((T *)Data)[i]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    void Empty(INT Slack = 0) { FArray::Empty(sizeof(T), Slack); }
};

// Most members of the string are recorded units of their own.
class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(ENoInit) : TArray<TCHAR>(E_NoInit) {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT InStr(const TCHAR *SubStr, UBOOL Right = 0) const;
    FString Mid(INT Start, INT Count = 0x7fffffff) const;
};

struct FNameEntry {
    INT         Index;
    DWORD       Flags;
    FNameEntry *HashNext;
    TCHAR       Name[64];
};
extern TArray<FNameEntry *> FName_Names;

enum EName { NAME_None = 0 };

class FName {
public:
    FName() {}
    FName(EName N) : Index(N) {}
    const TCHAR *operator*() const { return FName_Names(Index)->Name; }
    INT GetIndex() const { return Index; }

    INT Index;
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();
    void __cdecl Logf(const TCHAR *Format, ...);
};
extern FOutputDevice *GError;

struct FGuid {
    DWORD A, B, C, D;
};

class UObject;
class UClass;
class UFunction;

class FArchive {
public:
    FArchive();
    virtual ~FArchive() {}
    virtual void Serialize(void *Data, INT Count);
    virtual void SerializeBits(void *Data, INT CountBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD Num, DWORD Max);
    // The compiler lays the overloads out in reverse: slot 6 takes the object, slot 7 the name.
    virtual FArchive &operator<<(FName &Name);
    virtual FArchive &operator<<(UObject *&Object);
    virtual INT MapName(FName *Name);
    virtual INT MapObject(UObject *Object);
    virtual INT Tell();
    virtual INT TotalSize();
    virtual UBOOL AtEnd();

    BYTE  unk_04[0x28];
    UBOOL ArIsError;                    // +0x2c
    UBOOL ArIsCriticalError;
    INT   unk_34;
    INT   unk_38;                       // +0x38
    INT   unk_3c;
};

class FUnknown {
public:
    FUnknown() {}
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
};

enum EObjectFlags { RF_Destroyed = 0x00800000, RF_DebugDestroy = 0x80000000 };

class UObject : public FUnknown {
public:
    UObject() {}
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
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

    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    static inline UObject *StaticConstructObject(UClass *InClass, UObject *InOuter, FName InName,
                                                 DWORD SetFlags, UObject *Template,
                                                 FOutputDevice *Error, UObject *SubobjectRoot);

    FName GetFName() const { return Name; }
    const TCHAR *GetName() const { return *Name; }
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    UBOOL ConditionalDestroy()
    {
        if (Index != INDEX_NONE && !(ObjectFlags & RF_Destroyed)) {
            ObjectFlags = (ObjectFlags & ~(RF_DebugDestroy | RF_Destroyed)) | RF_Destroyed;
            Destroy();
            return 1;
        }
        return 0;
    }

    INT     Index;
    BYTE    unk_08[0x1c - 0x8];
    DWORD   ObjectFlags;                // +0x1c
    FName   Name;                       // +0x20
    UClass *Class;
};
extern UObject *GObjTransientPkg;

class UClass : public UObject {
public:
    BYTE         unk_28[0xac - 0x28];
    TArray<BYTE> Defaults;              // +0xac
    BYTE         unk_b8[0x104 - 0xb8];
    void (*ClassConstructor)(void *);   // +0x104
};

// The object that holds the default values of a class.
template <class T> inline T *GetDefault() { return (T *)&T::StaticClass()->Defaults(0); }

inline UObject *UObject::StaticConstructObject(UClass *InClass, UObject *InOuter, FName InName,
                                               DWORD SetFlags, UObject *Template,
                                               FOutputDevice *Error, UObject *SubobjectRoot)
{
    UObject *Result = StaticAllocateObject(InClass, InOuter, InName, SetFlags, Template, Error, 0,
                                           SubobjectRoot);
    if (Result)
        (*InClass->ClassConstructor)(Result);
    return Result;
}

// A hash map; retail builds and destroys these out of line.
template <class TK, class TV> class TMap {
public:
    TMap();
    ~TMap();

    BYTE unk_00[0x14];
};

// One package that both ends agreed on: 0x44 bytes.
struct FPackageInfo {
    FString  URL;
    UObject *Linker;
    UObject *Parent;                    // +0x10
    FGuid    Guid;
    INT      FileSize;                  // +0x24
    BYTE     unk_28[0x38 - 0x28];
    INT      LocalGeneration;           // +0x38
    INT      RemoteGeneration;
    DWORD    PackageFlags;              // +0x40
};

// The numbering of objects and names that both ends share: 0x70 bytes.
class UPackageMap : public UObject {
public:
    UPackageMap();
    virtual ~UPackageMap();

    TArray<FPackageInfo> List;          // +0x28
    TMap<UObject *, void *> ClassFieldIndices;      // +0x34
    TMap<UObject *, INT> LinkerMap;                 // +0x48
    TArray<INT>          NameIndices;               // +0x5c
    BYTE                 unk_68[0x70 - 0x68];
};

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

enum { MAX_CHANNELS = 511 };
enum { MAX_PACKETID = 16384 };
enum { MAX_CHSEQUENCE = 1024 };
enum { LAG_PACKETS = 256 };             // name invented
enum { MAX_PLAYERS = 8 };               // name invented

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open, USOCK_Timeout };
enum EChannelType { CHTYPE_None, CHTYPE_Control, CHTYPE_Actor, CHTYPE_File, CHTYPE_MAX = 8 };

class UNetConnection;
class UNetDriver;
class UChannel;

extern BYTE GShift[8];
extern INT GMovementCount;               // name invented

// The numbers of packets and bunches wrap; the difference is taken in half the range either way.
inline INT BestSignedDifference(INT Value, INT Reference, INT Max)
{
    return ((Value - Reference + Max / 2) & (Max - 1)) - Max / 2;
}
inline INT MakeRelative(INT Value, INT Reference, INT Max)
{
    return Reference + BestSignedDifference(Value, Reference, Max);
}

#pragma pack(push, 4)
// An archive that packs fields of any bit width into a buffer.
class FBitWriter : public FArchive {
public:
    FBitWriter(INT InMaxBits);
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
    BYTE *GetData() { return &Buffer(0); }
    _WORD GetNumBits() const { return Num; }
    _WORD GetNumBytes() const { return (Num + 7) >> 3; }

    TArray<BYTE> Buffer;                // +0x40
    _WORD        Num;                   // +0x4c
    _WORD        Max;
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

// Reads what a bit writer packed.
class FBitReader : public FArchive {
public:
    FBitReader(BYTE *Src = 0, INT CountBits = 0);
    void SetData(FBitReader &Src, INT CountBits);
    BYTE ReadBit();
    DWORD ReadInt(DWORD Max)
    {
        DWORD Value = 0;
        SerializeInt(Value, Max);
        return Value;
    }
    UBOOL IsError() const { return ArIsError; }

    TArray<BYTE> Buffer;                // +0x40
    _WORD        Num;                   // +0x4c
    _WORD        Pos;
};

// One incoming bunch of a channel.
class FInBunch : public FBitReader {
public:
    FInBunch(UNetConnection *InConnection) : Next(0), Connection(InConnection)
    {
        unk_38 = 10000;
    }
    FInBunch(const FInBunch &Other);

    FInBunch       *Next;               // +0x50
    UNetConnection *Connection;
    INT             ChIndex;
    INT             ChType;
    INT             ChSequence;         // +0x60
    INT             PacketId;
    BYTE            bOpen;              // +0x68
    BYTE            bClose;
    BYTE            bReliable;
};

// One outgoing bunch of a channel.
class FOutBunch : public FBitWriter {
public:
    FOutBunch() : FBitWriter(0) {}
    FOutBunch(UChannel *InChannel, UBOOL bInClose);
    FOutBunch(const FOutBunch &Other);
    FOutBunch &operator=(const FOutBunch &Other);

    FOutBunch *Next;                    // +0x50
    UChannel  *Channel;
    DOUBLE     Time;                    // +0x58
    INT        ChIndex;                 // +0x60
    INT        ChType;
    INT        ChSequence;
    INT        PacketId;                // +0x6c
    BYTE       bOpen;
    BYTE       bClose;
    BYTE       bReliable;
    BYTE       ReceivedAck;             // +0x73
};

// A game address: protocol, host, port, map and options.
class FURL {
public:
    FURL(const FURL &Other);
    ~FURL();

    FString         Protocol;
    FString         Host;
    INT             Port;
    FString         Map;
    TArray<FString> Op;
    FString         Portal;
    INT             Valid;
};

// Told when the player is taken elsewhere.
class UTravelNotify : public UObject {
public:
    void eventUnknown1411(BYTE A);      // name index 0x1411, not recovered
};
extern UTravelNotify *GTravelNotifyObject;

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

class AActor : public UObject {
public:
    void eventUnknown83f93(INT A);      // name index 0x83f93, not recovered
};

// A player, local or behind a connection: 0x68 bytes.
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UPlayer() {}
    virtual ~UPlayer();
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    AActor *Actor;                      // +0x30
    BYTE    unk_34[0x44 - 0x34];
    INT     CurrentNetSpeed;            // +0x44
    INT     ConfiguredInternetSpeed;    // +0x48
    INT     ConfiguredLanSpeed;
    BYTE    unk_50[0x68 - 0x50];
};

// The package map of a connection: 0x74 bytes.
class UPackageMapLevel : public UPackageMap {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UPackageMapLevel(UNetConnection *InConnection) : Connection(InConnection) {}
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0)
    {
        return StaticAllocateObject(StaticClass(), InOuter, InName, Flags, 0, GError, 0, 0);
    }

    UNetConnection *Connection;         // +0x70
};

// A record unpacked from a table of sources; its use is not established. Name invented.
struct FMovementRecord {
    BYTE Data[0x1048];
};
extern void **GMovementSources;         // name invented
void UnpackMovementRecord(void *Buffer, INT Size);

class UNetConnection : public UPlayer {
public:
    UNetConnection(UNetDriver *InDriver, const FURL &InURL);
    virtual ~UNetConnection();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void LowLevelSend(void *Data, INT Count);
    virtual void InitOut();
    virtual void SendAck(INT PacketId, UBOOL FirstTime);
    virtual void FlushNet();
    virtual void Tick();

    void SendPackageMap();              // name invented
    void ReceivedPacket(FBitReader &Reader);
    void ReceivedNak(INT NakPacketId);
    void PreSend(INT SizeBits);
    void PurgeAcks();
    INT SendRawBunch(FOutBunch &Bunch, UBOOL InAllowMerge);
    UChannel *CreateChannel(EChannelType ChType, UBOOL bOpenedLocally, INT ChIndex = INDEX_NONE);
    void UpdateNetSpeed();              // name invented
    void UpdateMovement();              // name invented
    FMovementRecord *GetMovementRecord(BYTE Key);

    UNetDriver        *Driver;          // +0x68
    EConnectionState   State;
    FURL               URL;             // +0x70
    UPackageMap       *PackageMap;      // +0xb4
    INT                unk_b8;
    INT                ProtocolVersion; // +0xbc
    INT                MaxPacket;       // +0xc0, in bits
    INT                PacketOverhead;
    UBOOL              InternalAck;     // +0xc8
    INT                unk_cc;
    INT                NegotiatedVer;   // +0xd0
    INT                unk_d4;
    FString            RequestURL;      // +0xd8
    DOUBLE             LastReceiveTime; // +0xe4
    DOUBLE             LastSendTime;    // +0xec
    DOUBLE             LastTickTime;    // +0xf4
    DOUBLE             LastRepTime;     // +0xfc
    FBitWriterMark     LastStart;       // +0x104
    FBitWriterMark     LastEnd;         // +0x10c
    UBOOL              AllowMerge;      // +0x114
    UBOOL              TimeSensitive;
    FOutBunch         *LastOutBunch;
    FOutBunch          LastOut;         // +0x120
    DOUBLE             StatUpdateTime;  // +0x194
    FLOAT              StatPeriod;
    FLOAT              InRate;          // +0x1a0
    FLOAT              OutRate;
    FLOAT              InPackets;
    FLOAT              OutPackets;
    FLOAT              InBunches;       // +0x1b0
    FLOAT              OutBunches;
    FLOAT              InLoss;
    FLOAT              OutLoss;
    FLOAT              InOrder;         // +0x1c0
    FLOAT              OutOrder;
    FLOAT              unk_1c8;
    FLOAT              unk_1cc;
    FLOAT              BestLag;         // +0x1d0
    FLOAT              AvgLag;
    FLOAT              LagAcc;          // +0x1d8
    FLOAT              BestLagAcc;
    INT                InLossAcc;       // +0x1e0
    INT                OutLossAcc;
    INT                InPktAcc;        // +0x1e8
    INT                OutPktAcc;
    INT                InBunAcc;        // +0x1f0
    INT                OutBunAcc;
    INT                InByteAcc;       // +0x1f8
    INT                OutByteAcc;
    INT                InOrdAcc;        // +0x200
    INT                OutOrdAcc;
    INT                unk_208;
    INT                unk_20c;
    INT                LagCount;        // +0x210
    INT                BadTicks;        // +0x214, name invented
    DOUBLE             LastTime;        // +0x218
    DOUBLE             FrameTime;
    DOUBLE             CumulativeTime;  // +0x228
    DOUBLE             AverageFrameTime;
    INT                CountedFrames;   // +0x238
    FBitWriter         Out;             // +0x23c
    FBitWriter         SendBunchHeader; // +0x28c
    DOUBLE             OutLagTime[LAG_PACKETS];     // +0x2dc
    INT                OutLagPacketId[LAG_PACKETS]; // +0xadc
    INT                InPacketId;      // +0xedc
    INT                OutPacketId;
    INT                OutAckPacketId;  // +0xee4
    INT                unk_ee8;
    INT                unk_eec;
    UChannel          *Channels[MAX_CHANNELS];      // +0xef0
    INT                OutReliable[MAX_CHANNELS];   // +0x16ec
    INT                InReliable[MAX_CHANNELS];    // +0x1ee8
    TArray<INT>        QueuedAcks;      // +0x26e4
    TArray<INT>        ResendAcks;      // +0x26f0
    TArray<UChannel *> OpenChannels;    // +0x26fc
    TArray<AActor *>   SentTemporaries; // +0x2708
    FMovementRecord    MovementRecords[2];  // +0x2714
    BYTE               MovementKeys[2]; // +0x47a4, name invented
    INT                MovementCountdown;   // +0x47a8, name invented
    INT                CurrentMovement; // +0x47ac, name invented
    BYTE               unk_47b0[0x47bc - 0x47b0];
    INT                unk_47bc;
    BYTE               unk_47c0[0x49c0 - 0x47c0];
    AActor            *MutedPlayers[MAX_PLAYERS];   // +0x49c0, name invented
};

class FNetworkNotify {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual UBOOL NotifyAcceptingChannel(UChannel *Channel) = 0;
};

class UNetDriver : public UObject {
public:
    BYTE                     unk_28[0x4];
    TArray<UNetConnection *> ClientConnections; // +0x2c
    UNetConnection          *ServerConnection;  // +0x38
    FNetworkNotify          *Notify;
    BYTE                     unk_40[0x4];
    DOUBLE                   Time;              // +0x44
    FLOAT                    ConnectionTimeout; // +0x4c
    FLOAT                    InitialConnectTimeout;
    FLOAT                    KeepAliveTime;     // +0x54
    BYTE                     unk_58[0x8c - 0x58];
    INT                      QueuedBytes;       // +0x8c
    BYTE                     unk_90[0xfc - 0x90];
    UBOOL                    bLan;              // +0xfc
};

// A stream of bunches over a connection: 0x58 bytes.
class UChannel : public UObject {
public:
    virtual void Init(UNetConnection *InConnection, INT InChIndex, UBOOL InOpenedLocally);
    virtual void SetClosingFlag();
    virtual void Close();
    virtual void ReceivedBunch(FInBunch &Bunch);
    virtual void ReceivedNak(INT NakPacketId);
    virtual void Tick();

    static UClass *ChannelClasses[CHTYPE_MAX];
    static UBOOL IsKnownChannelType(INT Type);

    void ReceivedAcks();
    UBOOL ReceivedSequencedBunch(FInBunch &Bunch);
    INT SendBunch(FOutBunch *Bunch, UBOOL Merge);
    void ReceivedRawBunch(FInBunch &Bunch);

    UNetConnection *Connection;         // +0x28
    INT             ChIndex;
    INT             OpenPacketId;       // +0x30
    INT             NumInRec;
    INT             NumOutRec;
    INT             unk_3c;
    FInBunch       *InRec;              // +0x40
    FOutBunch      *OutRec;
    INT             unk_48;
    BYTE            unk_4c[0x54 - 0x4c];
    _WORD           ChType;             // +0x54
    _WORD           OpenTemporary : 1;  // +0x56
    _WORD           OpenedLocally : 1;
    _WORD           Broken : 1;
    _WORD           bTornOff : 1;
    _WORD           OpenAcked : 1;
    _WORD           Closing : 1;
};

// The first channel, which also takes the log lines meant for the other side.
class UControlChannel : public UChannel, public FOutputDevice {
};
#pragma pack(pop)

#endif // VERSUS_NET_CONNECTION_TYPES_H
