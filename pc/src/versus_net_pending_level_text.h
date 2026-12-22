// versus_net_pending_level_text.h -- a level being joined over the network and what it talks to
//
// Class names are the engine's own registrations. Member offsets come from the retail code between
// 0xca160 and 0xcab00; member names follow the role the code gives each of them.
#ifndef VERSUS_NET_PENDING_LEVEL_TEXT_H
#define VERSUS_NET_PENDING_LEVEL_TEXT_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
}

inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

enum { INDEX_NONE = -1 };

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
    }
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
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(const TArray &Other);
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count = 1);
};

template <class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class FString : public FArray {
public:
    FString() {}
    FString(const FString &Other);
    FString(INT Count, const TCHAR *Text);
    ~FString();
    FString &operator=(const TCHAR *Other);
    FString &operator+=(const TCHAR *Text);
    UBOOL operator==(const TCHAR *Other) const;
    UBOOL operator!=(const FString &Other) const { return appStricmp(**this, *Other) != 0; }
    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    FString Left(INT Count) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

// The address of a level: protocol://host:port/map?option#portal
class FURL {
public:
    FString         Protocol;       // +0x00
    FString         Host;           // +0x0c
    INT             Port;           // +0x18
    FString         Map;            // +0x1c
    TArray<FString> Op;             // +0x28
    FString         Portal;         // +0x34
    INT             Valid;          // +0x40

    static FString DefaultProtocol;
    static FString DefaultHost;
    static INT     DefaultPort;

    FURL(const FURL &Other);
    ~FURL();
    FString String(UBOOL bFullyQualified = 0) const;
};

struct FNameEntry {
    INT         Index;
    DWORD       Flags;
    FNameEntry *HashNext;
    TCHAR       Name[1];
};
extern TArray<FNameEntry *> FName_Names;    // the global name table

enum EName { NAME_None = 0, NAME_Log = 588, NAME_TravelError = 0x1411 };

class FName {
public:
    INT Index;

    FName(EName N) : Index(N) {}
    INT GetIndex() const { return Index; }
    const TCHAR *operator*() const { return FName_Names(Index)->Name; }
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();
    void Logf(const TCHAR *Format, ...);
};

class UClass;
class UFunction;

// The root of the object classes: 0x28 bytes, 22 virtual functions.
class UObject {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual ~UObject();             // +0x0c
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);  // +0x10
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10();
    virtual void VirtualSlot11(); virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21();

    BYTE    unk_4[0x20 - 0x4];
    FName   Name;                   // +0x20
    UClass *Class;                  // +0x24

    FName GetFName() const { return Name; }
    const TCHAR *GetName() const { return *Name; }
    inline UBOOL IsA(UClass *SomeBase) const;
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    static UObject *CreatePackage(UObject *InOuter, const TCHAR *PackageName);
};

class UClass : public UObject {
public:
    UClass *SuperField;             // +0x28
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

class UPackage : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// The object as a T, or 0 when it is not one.
template <class T> T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

struct FGuid {
    DWORD A, B, C, D;

    FGuid() {}
    FGuid(DWORD InA, DWORD InB, DWORD InC, DWORD InD) : A(InA), B(InB), C(InC), D(InD) {}
};

class FArchive {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10();
    virtual INT TotalSize();        // +0x2c
};

// An open package file.
class ULinkerLoad : public UObject {
public:
    UObject  *LinkerRoot;           // +0x28
    BYTE      unk_2c[0x34 - 0x2c];
    DWORD     PackageFlags;         // +0x34
    BYTE      unk_38[0x50 - 0x38];
    FGuid     Guid;                 // +0x50
    BYTE      unk_60[0x94 - 0x60];
    FString   Filename;             // +0x94
    BYTE      unk_a0[0x4f8 - 0xa0];
    FArchive *Loader;               // +0x4f8
};

// One package that both ends agreed on: 0x44 bytes.
struct FPackageInfo {
    FString      URL;               // +0x00
    ULinkerLoad *Linker;            // +0x0c
    UObject     *Parent;            // +0x10
    FGuid        Guid;              // +0x14
    INT          FileSize;          // +0x24
    INT          ObjectBase;        // +0x28
    INT          ObjectCount;       // +0x2c
    INT          NameBase;          // +0x30
    INT          NameCount;         // +0x34
    INT          LocalGeneration;   // +0x38
    INT          RemoteGeneration;  // +0x3c
    DWORD        PackageFlags;      // +0x40

    FPackageInfo(ULinkerLoad *InLinker = 0)
        : Linker(InLinker), Parent(InLinker ? InLinker->LinkerRoot : 0),
          Guid(InLinker ? InLinker->Guid : FGuid(0, 0, 0, 0)),
          FileSize(InLinker ? InLinker->Loader->TotalSize() : 0), ObjectBase(INDEX_NONE),
          ObjectCount(INDEX_NONE), NameBase(INDEX_NONE), NameCount(INDEX_NONE),
          LocalGeneration(0), RemoteGeneration(0),
          PackageFlags(InLinker ? InLinker->PackageFlags : 0)
    {
        if (InLinker && *InLinker->Filename && (InLinker->PackageFlags & 1))
            URL = *InLinker->Filename;
    }
};

class UPackageMap : public UObject {
public:
    TArray<FPackageInfo> List;      // +0x28
};

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open };

// Engine.NetConnection.
class UNetConnection : public UObject, public FOutputDevice {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void FlushNet();        // +0x70

    BYTE             unk_2c[0x44 - 0x2c];
    INT              CurrentNetSpeed;       // +0x44
    BYTE             unk_48[0x6c - 0x48];
    EConnectionState State;                 // +0x6c
    BYTE             unk_70[0xb4 - 0x70];
    UPackageMap     *PackageMap;            // +0xb4
    BYTE             unk_b8[0xcc - 0xb8];
    INT              Challenge;             // +0xcc
    INT              NegotiatedVer;         // +0xd0
    INT              UserFlags;             // +0xd4
};

// Engine.NetDriver.
class UNetDriver : public UObject {
public:
    BYTE            unk_28[0x38 - 0x28];
    UNetConnection *ServerConnection;       // +0x38
};

// Engine.Engine. The slot names follow what the callers do with them.
class UEngine : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37(); virtual void VirtualSlot38();
    virtual INT ChallengeResponse(INT Challenge);   // +0x9c
    virtual void VirtualSlot40();
    virtual void SetProgress(const TCHAR *Title, const TCHAR *Text, FLOAT Seconds);     // +0xa4
};

// Who hears about new connections. Slot names follow what the retail tables hold.
class FNetworkNotify {
public:
    virtual INT NotifyAcceptingConnection();
    virtual void NotifyAcceptedConnection(UNetConnection *Connection);
    virtual UBOOL NotifyAcceptingChannel(void *Channel);
    virtual class ULevel *NotifyGetLevel();
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);
};

class ULevelBase : public UObject, public FNetworkNotify {
public:
    BYTE        unk_2c[0xec - 0x2c];
    UNetDriver *NetDriver;          // +0xec
    UEngine    *Engine;             // +0xf0
    FURL        URL;                // +0xf4
};

// A level that is still being joined.
class UPendingLevel : public ULevelBase {
public:
    BYTE  unk_138[0x13c - 0x138];
    UBOOL bSuccess;                 // +0x13c: the server let the player in, name inferred
    UBOOL unk_140;                  // +0x140
    UBOOL bLonePlayer;              // +0x144
};

class UNetPendingLevel : public UPendingLevel {
public:
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);
};

// What the two sides of a journey tell the script about.
class UTravelNotify : public UObject {
public:
    void eventTravelError(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked(NAME_TravelError), &Parms);
    }
};
extern UTravelNotify *GTravelNotifyObject;

// Contacts a host for a player who wants to travel there.
class FTravelLauncher {
public:
    bool ReceivedText(UNetConnection *From, const TCHAR *Text);
};

// Answers the players who ask the host to be let in.
class FTravelListener {
public:
    bool ReceivedText(const TCHAR *ServerURL, UNetConnection *From, const TCHAR *Text);
};

class FFileManager {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual INT FileSize(const TCHAR *Filename);    // +0x10
};
extern FFileManager *GFileManager;

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, DWORD &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FGuid &Value);
UBOOL ParseUBOOL(const TCHAR *Stream, const TCHAR *Match, UBOOL &Value);
INT ExtractNumberMarker_11960(TCHAR *Text);
const TCHAR *GetLocalizedPackageName(FName Package);
UBOOL appFindPackageFile(const TCHAR *Name, const FGuid *Guid, TCHAR *OutFilename);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

#endif // VERSUS_NET_PENDING_LEVEL_TEXT_H
