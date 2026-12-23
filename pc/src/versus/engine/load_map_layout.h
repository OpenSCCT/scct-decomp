// load_map_layout.h -- what UGameEngine::LoadMap touches: levels, actors, viewports, objects
//
// Class and script member names come from the class registrations and the script packages. A member
// without a script name is ours or stays unk_<offset>. Offsets come from the function at 0xe9890.
#ifndef VERSUS_ENGINE_LOAD_MAP_LAYOUT_H
#define VERSUS_ENGINE_LOAD_MAP_LAYOUT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/guid.h"
#include "../core/exec.h"
#include "../core/config_cache.h"
#include "../classes/object_globals.h"
#include "../service/travel_globals.h"
#include "../core/name.h"
#include "../object/field_iterator.h"
#include "../render/render_globals.h"
#include "../core/windows_system_types.h"
#include "engine_globals.h"
#include "../core/mem_cache.h"

typedef unsigned __int64 QWORD;

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *S);
extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src) { return wcscat(Dest, Src); }

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
DOUBLE appSeconds();
const TCHAR *appComputerName();
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template <class T> inline void Exchange(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

inline void *operator new(unsigned int, void *Mem) { return Mem; }

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    // Drops the items; keeps memory for Slack new ones.
    void Empty(INT ElementSize, INT Slack)
    {
        ArrayNum = 0;
        if (Slack) {
            if (ArrayMax != Slack) {
                ArrayMax = Slack;
                if (!Data)
                    Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
                else
                    Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
            }
        } else if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void Shrink(INT ElementSize)
    {
        if (ArrayMax != ArrayNum) {
            ArrayMax = ArrayNum;
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

// Whether the items of an array need their destructor called; names invented.
template <class T> struct TArrayItem {
    enum { HasDestructor = 0 };
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((T *)Data)[i]; }
    TArray &operator=(const TArray &Other);

    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    void Remove(INT Index, INT Count = 1)
    {
        if (TArrayItem<T>::HasDestructor)
            for (INT i = Index; i < Index + Count; i++)
                (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    void Shrink() { FArray::Shrink(sizeof(T)); }
    void Empty(INT Slack = 0)
    {
        if (TArrayItem<T>::HasDestructor)
            for (INT i = 0; i < ArrayNum; i++)
                (&(*this)(i))->~T();
        FArray::Empty(sizeof(T), Slack);
    }
};

#include "../core/name_table.h"
#include "../core/output_device.h"
#include "../core/debug_log.h"
#include "../math/core_math.h"

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString() { Empty(); }
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);
    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    FString Right(INT Count) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

// FAKEMATCH: the original is a plain FString. The link that built the game called its destructor
// (0x48b0) here and expanded it for the string before it; this class makes the first a call.
// Tried: a plain FString makes the call right once TArray::Remove has the three tests that the
// shipped editor shows in it. The link then calls IsProbing for PreBeginPlay and BeginPlay, which
// retail expands. With IsProbing as one return statement it expands the one for PostBeginPlay too,
// which retail calls. About five more statements ahead of that place would give the exact bytes;
// what they are is not known.
class FOptionsText : public FString {
public:
    FOptionsText(const TCHAR *In);
    ~FOptionsText();
};

// The string members of a script class: the class object constructs them.
class FStringNoInit : public FString {
public:
    FStringNoInit() {}
    FStringNoInit &operator=(const FString &Other)
    {
        FString::operator=(Other);
        return *this;
    }
    FStringNoInit &operator=(const TCHAR *Other)
    {
        FString::operator=(Other);
        return *this;
    }
};

template <> struct TArrayItem<FString> {
    enum { HasDestructor = 1 };
};

// A hash map: its pairs in the order they were added, and the chains that index them.
template <class TK, class TV> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        TK  Key;
        TV  Value;
    };

    TMapBase &operator=(const TMapBase &Other)
    {
        Pairs = Other.Pairs;
        HashCount = Other.HashCount;
        Rehash();
        return *this;
    }
    void Empty()
    {
        Pairs.Empty();
        HashCount = 8;
        Rehash();
    }
    void Rehash();

    TArray<TPair> Pairs;
    INT          *Hash;
    INT           HashCount;
};

template <> struct TArrayItem<TMapBase<FString, FString>::TPair> {
    enum { HasDestructor = 1 };
};
template <> struct TArrayItem<TMapBase<FString, DWORD>::TPair> {
    enum { HasDestructor = 1 };
};

// What players carry along to the next level, by player name.
typedef TMapBase<FString, FString> FTravelInfo;

// The renamed packages: pairs of package name and file name, ended by NAME_None.
struct FPackageFileName {
    INT          Package;
    const TCHAR *Filename;
};

// The file name a package goes by.
inline const TCHAR *GetLocalizedPackageName(FName Package)
{
    FPackageFileName *Entry = GPackageFileNames;
    for (INT i = 0; Entry->Package; Entry = &GPackageFileNames[++i])
        if (Entry->Package == Package.GetIndex())
            return Entry->Filename;
    return *Package;
}

struct FPointRegion {
    class AZoneInfo *Zone;
    INT              iLeaf;
    INT              ZoneNumber;
};


class FArchive {
public:
    virtual ~FArchive() {}

    BYTE unk_4[0x40 - 0x4];
};

// Marks what a garbage collection must keep.
class FArchiveTagUsed : public FArchive {
public:
    FArchiveTagUsed();

    class UObject *Context;
};

// Empties the cache while a level loads and restarts it on every way out of the function.
class FCacheTickGuard {
public:
    FCacheTickGuard() { GCache.Exit(); }
    ~FCacheTickGuard() { GCache.Tick(); }
};

// Facts about the machine; only the folder of saved games is used here.
struct FPlatformInfo {
    BYTE    unk_0[0x34];
    FString SavePath;               // +0x34, name inferred from its use
};
extern FPlatformInfo *GPlatformInfo;

class UClass;
class UFunction;
class ULinkerLoad;
class UPackageMap;

// Object flags; the names say what this function uses them for and are invented.
enum {
    OBJECT_Marked = 0x40,
    OBJECT_Discard = 0x400,         // the next collection takes the object
    OBJECT_LevelOnly = 0x800,
    OBJECT_Native = 0x4000000,
    OBJECT_Unreachable = 0x80000000
};

#define ANY_PACKAGE ((UObject *)-1)

#define MEMBER_OFFSET(Class, Member) ((INT)&((Class *)0)->Member)

#pragma pack(push, 4)
struct FStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;                // +0x1c: a bit for each event the state lets through
};
#pragma pack(pop)

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);  // +0x10
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void InitExecution();   // +0x38
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    UObject *GetOuter() const { return Outer; }
    FName GetFName() const { return Name; }
    const TCHAR *GetFullName() const;
    const TCHAR *GetName() const { return *Name; }
    DWORD GetFlags() const { return ObjectFlags; }
    void SetFlags(DWORD NewFlags) { ObjectFlags |= NewFlags; }
    void ClearFlags(DWORD OldFlags) { ObjectFlags &= ~OldFlags; }
    inline UBOOL IsA(UClass *SomeBase) const;
    // Whether the object lies inside another one.
    UBOOL IsIn(UObject *SomeOuter) const
    {
        for (UObject *It = GetOuter(); It; It = It->GetOuter())
            if (It == SomeOuter)
                return 1;
        return SomeOuter == 0;
    }
    // Whether the state the object is in lets it receive this event.
    UBOOL IsProbing(FName ProbeName);
    UFunction *FindFunctionChecked(FName InName, UBOOL Global = 0);

    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
                                     FName GroupName, FName ObjectName, UBOOL ExactClass);
    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
                                     FName GroupName, FName ObjectName, const TCHAR *Filename,
                                     DWORD LoadFlags, UPackageMap *Sandbox);
    static void SafeLoadError(DWORD LoadFlags, const TCHAR *Error, const TCHAR *Format, ...);
    static UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName,
                                   FName GroupName, FName ObjectName, const TCHAR *Filename,
                                   DWORD LoadFlags, UPackageMap *Sandbox);
    static ULinkerLoad *GetPackageLinker(UObject *InOuter, const TCHAR *InFilename, DWORD LoadFlags,
                                         UPackageMap *Sandbox, FGuid *CompatibleGuid,
                                         UBOOL *VersionMismatch, const TCHAR *Referencer);
    static void ResetLoaders(UObject *InOuter, UBOOL DynamicOnly, UBOOL ForceLazyLoad);
    static void BeginLoad();
    static void EndLoad();
    static void SerializeRootSet(FArchive &Ar, DWORD KeepFlags, DWORD RequiredFlags);
    static void PurgeGarbage();
    static void CollectGarbage(DWORD KeepFlags);

    INT          Index;
    UObject     *HashNext;
    FStateFrame *StateFrame;
    ULinkerLoad *Linker;
    INT          LinkerIndex;
    UObject     *Outer;
    DWORD        ObjectFlags;
    FName        Name;
    UClass      *Class;

    static TArray<UObject *>     GObjObjects;
    static TArray<ULinkerLoad *> GObjLoaders;
    static INT                   GObjBeginLoadCount;
};

// Whether an event reaches the object: events without a probe bit always do (0x40450).
inline UBOOL UObject::IsProbing(FName ProbeName)
{
    if (ProbeName.GetIndex() < NAME_ProbeFirst || ProbeName.GetIndex() >= NAME_ProbeEnd)
        return 1;
    return !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}

inline void UObject::BeginLoad()
{
    if (++GObjBeginLoadCount == 1) {
        for (INT i = 0; i < GObjLoaders.Num(); i++)
            ;       // a check that is compiled out
    }
}

inline void UObject::CollectGarbage(DWORD KeepFlags)
{
    if (!GNoGarbageCollection) {
        FArchiveTagUsed TagUsedAr;
        SerializeRootSet(TagUsedAr, KeepFlags, OBJECT_Marked);
        PurgeGarbage();
    }
}

void CompactObjectTable();
UBOOL SavePackage(UObject *InOuter, UObject *Base, DWORD TopLevelFlags, const TCHAR *Filename,
                  FOutputDevice *Error, ULinkerLoad *Conform);

class UField : public UObject {
public:
    UField *SuperField;             // +0x28
    UField *Next;                   // +0x2c
};

class UStruct : public UField {
public:
    UField *Children;               // +0x30
};

class UClass : public UStruct {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE  unk_34[0x10c - 0x34];
    DWORD ClassPrime;               // +0x10c
    DWORD ClassProduct;             // +0x110: the primes of the class and of all it derives from
};

class UProperty : public UField {
public:
    BYTE unk_30[0x3c - 0x30];
    INT  Offset;                    // +0x3c: of the member in an object
};

class UPackage : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class ULinkerLoad : public UObject {
public:
    void Verify();
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return SomeBase == 0;
}

// The object as a T, or 0 when it is not one.
template <class T> inline T *Cast(UObject *Src)
{
    if (Src && Src->IsA(T::StaticClass()))
        return (T *)Src;
    return 0;
}

template <class T> inline T *FindObject(UObject *InOuter, FName PackageName, FName GroupName,
                                        FName ObjectName, UBOOL ExactClass = 0)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), InOuter, PackageName, GroupName,
                                          ObjectName, ExactClass);
}

template <class T> inline T *LoadObject(UObject *InOuter, FName PackageName, FName GroupName,
                                        FName ObjectName, const TCHAR *Filename, DWORD LoadFlags,
                                        UPackageMap *Sandbox)
{
    return (T *)UObject::StaticLoadObject(T::StaticClass(), InOuter, PackageName, GroupName,
                                          ObjectName, Filename, LoadFlags, Sandbox);
}

// Walks every live object.
class FObjectIterator {
public:
    FObjectIterator() : Objects(&UObject::GObjObjects), Index(-1) { ++*this; }
    void operator++()
    {
        while (++Index < Objects->Num() && !(*Objects)(Index))
            ;
    }
    operator UBOOL() { return Index < Objects->Num(); }
    UObject *operator*() { return (*Objects)(Index); }
    UObject *operator->() { return (*Objects)(Index); }

protected:
    TArray<UObject *> *Objects;
    INT                Index;
};

// Walks the objects of one class.
template <class T> class TObjectIterator {
public:
    TObjectIterator() : Objects(&UObject::GObjObjects), Index(-1) { ++*this; }
    void operator++()
    {
        while (++Index < Objects->Num()
               && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
            ;
    }
    operator UBOOL() { return Index < Objects->Num(); }
    T *operator*() { return (T *)(*Objects)(Index); }
    T *operator->() { return (T *)(*Objects)(Index); }

protected:
    TArray<UObject *> *Objects;
    INT                Index;
};

class UPlayer;
class UViewport;
class ULevel;
class UEngine;
class AVolume;

// Values of the script enumerations this function compares with.
enum { NM_Client = 3 };
enum { PHYS_None = 0, PHYS_Rotating = 3 };
enum { LIGHT_EFFECT_22 = 22 };      // name invented

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void SetBase(AActor *NewBase, const FVector &NewFloor, INT bNotifyActor);   // +0xbc
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void SetZone(UBOOL bTest, UBOOL bForceRefresh);         // +0xec
    virtual void SetVolumes(const TArray<AVolume *> &Volumes);      // +0xf0
    virtual void VirtualSlot61();
    virtual void PostBeginPlay();                                   // +0xf8

#define FString FStringNoInit
#include "../object/script_members_actor.inl"
#undef FString

    void FindBase();

    void eventPreBeginPlay()
    {
        if (IsProbing(NAME_PreBeginPlay))
            ProcessEvent(FindFunctionChecked(NAME_PreBeginPlay), 0);
    }
    void eventBeginPlay()
    {
        if (IsProbing(NAME_BeginPlay))
            ProcessEvent(FindFunctionChecked(NAME_BeginPlay), 0);
    }
    void eventPostBeginPlay()
    {
        if (IsProbing(NAME_PostBeginPlay))
            ProcessEvent(FindFunctionChecked(NAME_PostBeginPlay), 0);
    }
    void eventPostNetBeginPlay() { ProcessEvent(FindFunctionChecked(NAME_PostNetBeginPlay), 0); }
    void eventSetInitialState() { ProcessEvent(FindFunctionChecked(NAME_SetInitialState), 0); }
};

class AVolume : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class APawn : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_2f8[0x40c - 0x2f8];
    INT  Health;                    // +0x40c
};

class AGameInfo : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void eventInitGame(const FString &Options, FString &Error);
    void eventDetailChange() { ProcessEvent(FindFunctionChecked(NAME_DetailChange), 0); }
};

// A floor of the map that the spectator camera snaps to.
struct FSnapCameraFloorStruct {
    FLOAT           FloorZ;
    class UTexture *FloorMapTexture;
};

class ALevelInfo : public AActor {
public:
#define FString FStringNoInit
#include "../object/script_members_zone_info.inl"
#include "../object/script_members_level_info.inl"
#undef FString
};

class APlayerController : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DWORD    unk_2f8;
    AActor  *Pawn;                  // +0x2fc
    BYTE     unk_300[0x4a4 - 0x300];
    UPlayer *Player;                // +0x4a4
};

// The address of a level: protocol://host:port/map?option#portal
struct FURL {
    UBOOL HasOption(const TCHAR *Test) const;
    const TCHAR *GetOption(const TCHAR *Match, const TCHAR *Default) const;

    FString         Protocol;       // +0x00
    FString         Host;           // +0x0c
    INT             Port;           // +0x18
    FString         Map;            // +0x1c
    TArray<FString> Op;             // +0x28
    FString         Portal;         // +0x34
    INT             Valid;          // +0x40
};

// The owner of a player controller: a viewport or a connection.
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    APlayerController *Actor;       // +0x30
};

class UNetConnection : public UPlayer {
public:
    BYTE         unk_34[0xb4 - 0x34];
    UPackageMap *PackageMap;        // +0xb4
};

class FNetworkNotify {
public:
    virtual void VirtualSlot0();
};

class UNetDriver : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE            unk_28[0x38 - 0x28];
    UNetConnection *ServerConnection;       // +0x38
    FNetworkNotify *Notify;                 // +0x3c
    BYTE            unk_40[0x4c - 0x40];
    FLOAT           ConnectionTimeout;      // +0x4c, role inferred
};

// One package that both ends agreed on: 0x44 bytes.
struct FPackageInfo {
    FString      URL;
    ULinkerLoad *Linker;            // +0x0c
    UObject     *Parent;            // +0x10
    FGuid        Guid;              // +0x14
    INT          FileSize;
    INT          ObjectBase;
    INT          ObjectCount;
    INT          NameBase;
    INT          NameCount;
    INT          LocalGeneration;   // +0x38
    INT          RemoteGeneration;  // +0x3c
    DWORD        PackageFlags;
};

class UPackageMap : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void Compute();         // +0x70

    TArray<FPackageInfo> List;      // +0x28
};

class UMaterial : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual UBOOL VirtualSlot32();  // +0x80
};

// A batch of level triangles with one material; name inferred.
struct FBspSection {
    BYTE       unk_0[0x20];
    UMaterial *Material;            // +0x20
    DWORD      unk_24;              // +0x24
    BYTE       unk_28[0x38 - 0x28];
};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    INT        unk_4;
    QWORD      Connectivity;        // +0x08: a bit for each zone this one opens into
};

class UModel : public UObject {
public:
    BYTE                    unk_28[0xd4 - 0x28];
    TArray<FBspSection>     Sections;       // +0xd4
    BYTE                    unk_e0[0x114 - 0xe0];
    TArray<FZoneProperties> Zones;          // +0x114
};

enum { ZONE_LIMIT = 64 };           // name invented: the bits of FZoneProperties::Connectivity

// An array and the object that owns it.
struct FActorList : public TArray<AActor *> {
    UObject *Owner;
};

class ULevelBase : public UObject, public FNetworkNotify {
public:
    TArray<AActor *> Actors;        // +0x2c
    BYTE             unk_38[0x5c - 0x38];
    FActorList       ActorLists[9]; // +0x5c: actors by class, names inferred
    UNetDriver      *NetDriver;     // +0xec
    UEngine         *Engine;        // +0xf0
    FURL             URL;           // +0xf4
};

class ULevel : public ULevelBase {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    // RVA 0x11a790
    UBOOL DestroyActor(AActor *Actor, UBOOL bNetForce = 0);
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);
    void CleanupDestroyed(UBOOL bForce);
    void SetActorCollision(UBOOL bCollision, UBOOL unk_2);          // 0xf5df0, name inferred
    UBOOL Listen(FString &Error);                                   // 0xf76f0, name inferred
    void EmptyLists();                                              // 0xf5500, name invented
    UBOOL IsClient() const { return NetDriver && NetDriver->ServerConnection; }
    void SortActor(AActor *Actor);                                  // 0xf50f0, name invented
    void SetLevelSetting(INT Mode);                                 // 0xf5660, name invented

    DWORD       unk_138;                    // +0x138
    UModel     *Model;                      // +0x13c
    BYTE        unk_140[0x190 - 0x140];
    DOUBLE      TimeSeconds;                // +0x190
    FTravelInfo TravelInfo;                 // +0x198
    BYTE        unk_1ac[0x3a48 - 0x1ac];
    class FCollisionHash *Hash;             // +0x3a48
    BYTE        unk_3a4c[0x3a5c - 0x3a4c];
    INT         iFirstDynamicActor;         // +0x3a5c
    INT         iFirstNetRelevantActor;     // +0x3a60, name inferred
    BYTE        unk_3a64[0x3a68 - 0x3a64];
    BYTE        ZoneDist[ZONE_LIMIT][ZONE_LIMIT];   // +0x3a68, name inferred
};

// A level that is still being joined over the network.
class UPendingLevel : public ULevelBase {
public:
    virtual void VirtualSlot22();
    virtual UNetDriver *GetDriver();        // +0x5c, name inferred

    BYTE  unk_138[0x144 - 0x138];
    UBOOL unk_144;                          // +0x144
};

class FRenderInterface {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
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
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
};

class UInput : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void ResetInput();              // +0x70, name inferred
};

class URenderDevice : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void Flush(UViewport *Viewport);    // +0x78, name inferred

    BYTE  unk_28[0x44 - 0x28];
    UBOOL bHighDetailActors;                // +0x44, name inferred
    UBOOL bSuperHighDetailActors;           // +0x48, name inferred
};

// The menu controller of a viewport.
class UGUIController : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void eventLoadMenuClasses(UBOOL bInLobby)
    {
        struct { UBOOL bInLobby; } Parms;
        Parms.bInLobby = bInLobby;
        ProcessEvent(FindFunctionChecked(NAME_LoadMenuClasses), &Parms);
    }

    BYTE     unk_28[0xe64 - 0x28];
    BITFIELD unk_e64_0 : 2;                 // +0xe64
    BITFIELD bCanHandleRJ45Events : 1;
};

class UViewport : public UPlayer {
public:
    BYTE              unk_34[0x64 - 0x34];
    UGUIController   *Controller;           // +0x64
    BYTE              unk_68[0x6c - 0x68];
    UInput           *Input;                // +0x6c
    URenderDevice    *RenDev;               // +0x70
    BYTE              unk_74[0x140 - 0x74];
    FRenderInterface *RI;                   // +0x140
};

class UClient : public UObject, public FExec {
public:
    TArray<UViewport *> Viewports;          // +0x2c
};

class UAudioSubsystem : public UObject, public FExec {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void SetViewport(UViewport *Viewport);              // +0x60
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void PlayMusic(class USound *Song, INT unk_2);      // +0x7c, name inferred
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual UViewport *GetViewport();                           // +0xc4
    virtual void CleanUp();                                     // +0xc8: called around a load
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void SetMap(FString Map);                           // +0x100, name inferred
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void Mute();                                        // +0x110: called when it is ready
};

// What the engine keeps at +0x44.
class UEnginePart_44 : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();           // +0x60
};

class UEngine : public UObject, public FExec {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void Flush(UBOOL AllowPrecache);    // +0x6c
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();

    UObject         *Cylinder;              // +0x2c
    UClient         *Client;                // +0x30
    UAudioSubsystem *Audio;                 // +0x34
    BYTE             unk_38[0x44 - 0x38];
    UEnginePart_44  *unk_44;                // +0x44
    BYTE             unk_48[0x94 - 0x48];
    INT              unk_94;                // +0x94
    BYTE             unk_98[0x130 - 0x98];
};

class UGameEngine : public UEngine {
public:
    virtual void VirtualSlot48();
    // Loads a level and makes it the current one.
    virtual ULevel *LoadMap(const FURL &URL, UPendingLevel *Pending, const FTravelInfo *TravelInfo,
                            FString &Error, UBOOL unk_5);
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void NotifyLevelChange();       // +0xdc

    ULevel        *GLevel;                  // +0x130
    ULevel        *GEntry;                  // +0x134
    UPendingLevel *GPendingLevel;           // +0x138
    FURL           LastURL;                 // +0x13c
};

// Gives every viewport of a client a player in the level; name invented.
void SpawnViewportActors(UClient *Client, ULevel *Level, const FURL &URL);

// One measured value of the graph.
struct FStatGraphLine {
    UBOOL         bHideLine;
    TArray<FLOAT> DataHistory;              // +0x04
    INT           WritePos;
    FColor        LineColor;
    FString       LineName;                 // +0x18
    FLOAT         YRange[2];
    FLOAT         AutoScale;
    UBOOL         bAutoScale;
};

template <> struct TArrayItem<FStatGraphLine> {
    enum { HasDestructor = 1 };
};

// A graph of measured values.
class FStatGraph {
public:
    void Reset()
    {
        Lines.Empty();
        LineNameMap.Empty();
    }

    UBOOL                    bHideGraph;
    UBOOL                    bLockScale;
    TMapBase<FString, DWORD> LineNameMap;   // +0x08
    TArray<FStatGraphLine>   Lines;         // +0x1c
};

// Deletes an object and forgets it; name invented.
template <class T> inline void DeleteAndClear(T *&Object)
{
    delete Object;
    Object = 0;
}

// A vertex buffer that follows one vertex stream; the pools form a list.
class FVertexPool {
public:
    ~FVertexPool()
    {
        if (NextPool)
            delete NextPool;
    }
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();

    BYTE         unk_4[0x1c - 0x4];
    FVertexPool *NextPool;                  // +0x1c
};

// The object that tells the script about travel errors.
class UTravelNotify : public UObject {
public:
    void eventErrorEventLAN(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked(NAME_ErrorEventLAN), &Parms);
    }
};

extern "C" __declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME *SystemTime);

inline void appSystemTime(INT &Year, INT &Month, INT &DayOfWeek, INT &Day, INT &Hour, INT &Min,
                          INT &Sec, INT &MSec)
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    Year = st.wYear;
    Month = st.wMonth;
    DayOfWeek = st.wDayOfWeek;
    Day = st.wDay;
    Hour = st.wHour;
    Min = st.wMinute;
    Sec = st.wSecond;
    MSec = st.wMilliseconds;
}

#endif // VERSUS_LOAD_MAP_LAYOUT_H
