// versus_save_package.h -- the classes that saving a package uses
//
// Classes, members and flags follow the recorded linker units and the texts of the program: the guard
// names and asserts of the shipped editor's SavePackage (TagExports, TagImports, SortNames,
// "object.Class->GetOuter()") and "Graph is linked to external private object". Names of helpers
// that no text gives are ours. Offsets and sizes are read from the retail code.
#ifndef VERSUS_SAVE_PACKAGE_H
#define VERSUS_SAVE_PACKAGE_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

enum { INDEX_NONE = -1 };

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src, unsigned int Count);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Num, unsigned int Width,
                                         int (__cdecl *Compare)(const void *, const void *));
}

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
void __cdecl appThrowf(const TCHAR *Format, ...);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src) { return wcscat(Dest, Src); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }

// Copies at most Count characters, the terminator included.
inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT Count)
{
    wcsncpy(Dest, Src, Count);
    Dest[Count - 1] = 0;
    return Dest;
}

#include "versus_app_memzero.h"

template <class T> inline void Exchange(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

#define PATH_SEPARATOR L"\\"
#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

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
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
    __forceinline INT AddZeroed(INT ElementSize, INT Count)
    {
        INT Index = Add(Count, ElementSize);
        appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
        return Index;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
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

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// Which elements an array has to destroy one by one. The name is ours.
template <class T> struct TElementTraits {
    enum { NeedsDestructor = 1 };
};
template <> struct TElementTraits<BYTE> {
    enum { NeedsDestructor = 0 };
};
template <> struct TElementTraits<TCHAR> {
    enum { NeedsDestructor = 0 };
};
template <> struct TElementTraits<INT> {
    enum { NeedsDestructor = 0 };
};
template <> struct TElementTraits<struct FGenerationInfo> {
    enum { NeedsDestructor = 0 };
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    explicit TArray(INT Count) { FArray::Add(Count, sizeof(T)); }
    TArray(const TArray &Other);
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    const T &operator()(INT Index) const { return static_cast<const T *>(Data)[Index]; }
    T &Last(INT c = 0) { return static_cast<T *>(Data)[ArrayNum - c - 1]; }
    // Elements that are plain data are copied as one block.
    TArray &operator=(const TArray &Other)
    {
        if (this != &Other) {
            Empty(Other.Num());
            appMemcpy(Data, Other.Data, Other.ArrayNum * sizeof(T));
            ArrayNum = Other.ArrayNum;
        }
        return *this;
    }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    __forceinline INT AddZeroed(INT Count = 1)
    {
        return FArray::AddZeroed(sizeof(T), Count);
    }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    INT FindItemIndex(const T &Item) const
    {
        for (INT Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return Index;
        return INDEX_NONE;
    }
    UBOOL FindItem(const T &Item, INT &Index) const;
    void Remove(INT Index, INT Count = 1)
    {
        if (TElementTraits<T>::NeedsDestructor)
            for (INT i = Index; i < Index + Count; i++)
                (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    void Empty(INT Slack = 0)
    {
        if (TElementTraits<T>::NeedsDestructor)
            for (INT i = 0; i < ArrayNum; i++)
                (&(*this)(i))->~T();
        FArray::Empty(sizeof(T), Slack);
    }
};

inline void *operator new(unsigned int, void *Mem) { return Mem; }
template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const TCHAR *In);
    ~FString() { Empty(); }
};

// The engine's hash map; its functions are units of their own.
template <class TK, class TI> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        TK Key;
        TI Value;
    };

    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    // Expanded in the destructor of TMap: retail keeps one copy of the two together at 0x1d130.
    __forceinline ~TMapBase()
    {
        if (Hash)
            GMalloc->Free(Hash);
        Hash = 0;
        HashCount = 0;
    }
    TI &Set(const TCHAR *Key, const TI &Value);
    TI *Find(const TK &Key);
    void Rehash();

protected:
    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

template <class TK, class TI> class TMap : public TMapBase<TK, TI> {
};

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[64];
};
extern TArray<FNameEntry *> FName_Names;

enum EName { NAME_None = 0, NAME_Warning = 0x237 };

class FName {
public:
    FName() {}
    FName(EName InIndex) : Index(InIndex) {}
    const TCHAR *operator*() const { return FName_Names(Index)->Name; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    INT GetIndex() const { return Index; }
    DWORD GetFlags() const { return FName_Names(Index)->Flags; }
    void SetFlags(DWORD Flags) const { FName_Names(Index)->Flags |= Flags; }
    static INT GetMaxNames() { return FName_Names.Num(); }
    static FNameEntry *GetEntry(INT i) { return FName_Names(i); }

    INT Index;
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();
    void __cdecl Logf(const TCHAR *Format, ...);
    void __cdecl Logf(EName Event, const TCHAR *Format, ...);
};
extern FOutputDevice *GError;
extern FOutputDevice *GLog;

// The device that also shows progress.
class FFeedbackContext : public FOutputDevice {
public:
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual UBOOL __cdecl StatusUpdatef(INT Numerator, INT Denominator, const TCHAR *Format, ...);
};
extern FFeedbackContext *GWarn;

class FFileManager {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual void VirtualSlot2() = 0;
    virtual void VirtualSlot3() = 0;
    virtual void VirtualSlot4() = 0;
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists, UBOOL EvenReadOnly) = 0;
    virtual void VirtualSlot6() = 0;
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenReadOnly,
                       UBOOL Attributes) = 0;
    virtual void VirtualSlot8() = 0;
    virtual void VirtualSlot9() = 0;
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree) = 0;
};
extern FFileManager *GFileManager;

struct FPlatformInfo {
    BYTE unk_0[0x68];
    INT Platform;
    TArray<FString> PlatformFiles;
};
extern FPlatformInfo *GPlatformInfo;

struct FGuid {
    DWORD A, B, C, D;
    FGuid() {}
    FGuid(DWORD InA, DWORD InB, DWORD InC, DWORD InD) : A(InA), B(InB), C(InC), D(InD) {}
};
extern "C" __declspec(dllimport) long __stdcall CoCreateGuid(FGuid *Guid);

// A new identifier.
inline FGuid appCreateGuid()
{
    FGuid Result(0, 0, 0, 0);
    CoCreateGuid(&Result);
    return Result;
}

class UObject;
class UClass;

// Object flags. Only those whose meaning the retail code shows are named.
enum EObjectFlags {
    RF_Public = 0x00000004,
    RF_TagImp = 0x00000008,
    RF_TagExp = 0x00000010,
    RF_LoadContextFlags = 0x00070000,
    RF_Load = 0x067f01a5
};

class FArchive {
public:
    FArchive()
        : ArVer(175), ArNetVer(2000), ArLicenseeVer(0), ArIsLoading(0), ArIsSaving(0),
          ArIsTrans(0), ArIsPersistent(0), ArForEdit(1), ArForClient(1), ArForServer(1),
          ArIsError(0), ArIsCriticalError(0), unk_34(3), unk_38(0), ArMaxSerializeSize(-1)
    {
    }
    virtual ~FArchive() {}
    virtual void Serialize(void *Data, INT Num);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void CountBytes(DWORD Num, DWORD Max);
    virtual FArchive &operator<<(FName &Name);
    virtual FArchive &operator<<(UObject *&Object);
    virtual INT MapName(FName *Name);
    virtual INT MapObject(UObject *Object);
    virtual INT Tell();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void Seek(INT Pos);

    INT ArVer;
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
    UBOOL ArIsPersistent;
    UBOOL ArForEdit;
    UBOOL ArForClient;
    UBOOL ArForServer;
    UBOOL ArIsError;
    UBOOL ArIsCriticalError;
    INT unk_34;
    INT unk_38;
    INT ArMaxSerializeSize;
};

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~UObject();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    class ULinkerLoad *Linker;
    INT LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UObject *GetOuter() const { return Outer; }
    UClass *GetClass() const { return Class; }
    INT GetIndex() const { return Index; }
    FName GetFName() const { return Name; }
    const TCHAR *GetName() const { return *Name; }
    DWORD GetFlags() const { return ObjectFlags; }
    inline UBOOL IsA(UClass *SomeBase) const;
    UBOOL IsInside(UObject *SomeOuter) const
    {
        for (UObject *It = GetOuter(); It; It = It->GetOuter())
            if (It == SomeOuter)
                return 1;
        return SomeOuter == 0;
    }
    inline const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Buffer = 0) const;
    inline const TCHAR *GetFullName(TCHAR *Buffer = 0) const;

    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    static void ResetLoaders(UObject *InOuter, UBOOL DynamicOnly, UBOOL ForceLazyLoad);
    static UBOOL SavePackage(UObject *InOuter, UObject *Base, DWORD TopLevelFlags,
                             const TCHAR *Filename, FOutputDevice *Error,
                             class ULinkerLoad *Conform);

    static TArray<UObject *> GObjObjects;
};
extern UObject *GObjTransientPkg;

class UField : public UObject {
public:
    UField *SuperField;
    UField *Next;
};

class UStruct : public UField {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UClass : public UStruct {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    UClass *GetSuperClass() const { return (UClass *)SuperField; }
};

class UPackage : public UObject {
public:
    INT unk_28;
    DWORD PackageFlags;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

extern TCHAR PathResult[];
extern const TCHAR FullNameNone[]; // L"None" at 0x10c6f900, a second copy of the text

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    const UClass *Base = SomeBase;
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == Base)
            return 1;
    return 0;
}

inline const TCHAR *UObject::GetPathName(UObject *StopOuter, TCHAR *Buffer) const
{
    TCHAR *Result = Buffer ? Buffer : PathResult;
    if (this != StopOuter) {
        *Result = 0;
        if (Outer != StopOuter) {
            Outer->GetPathName(StopOuter, Result);
            appStrcat(Result, L".");
        }
        appStrcat(Result, *Name);
    } else
        appSprintf(Result, L"None");
    return Result;
}

inline const TCHAR *UObject::GetFullName(TCHAR *Buffer) const
{
    TCHAR *Result = Buffer ? Buffer : PathResult;
    if (this) {
        appSprintf(Result, L"%s ", GetClass()->GetName());
        GetPathName(0, Result + wcslen(Result));
    } else
        appStrcpy(Result, FullNameNone);
    return Result;
}

template <class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

// Walks the elements of an array that are set.
template <class T> class TArrayIterator {
public:
    TArrayIterator(TArray<T> &InArray) : Array(InArray), Index(-1) { ++*this; }
    void operator++()
    {
        while (++Index < Array.Num() && !Array(Index))
            ;
    }
    operator UBOOL() { return Index < Array.Num(); }
    T &operator*() { return Array(Index); }
    T &operator->() { return Array(Index); }

protected:
    TArray<T> &Array;
    INT Index;
};

// Walks every live object.
class FObjectWalker : public TArrayIterator<UObject *> {
public:
    FObjectWalker() : TArrayIterator<UObject *>(UObject::GObjObjects) {}
};

// What one earlier save of the package held.
struct FGenerationInfo {
    INT ExportCount;
    INT NameCount;

    FGenerationInfo(INT InExportCount, INT InNameCount)
        : ExportCount(InExportCount), NameCount(InNameCount)
    {
    }
};

// The header of a package file.
struct FPackageFileSummary {
    INT Tag;
    INT FileVersion;
    DWORD PackageFlags;
    INT NameCount;
    INT NameOffset;
    INT ExportCount;
    INT ExportOffset;
    INT ImportCount;
    INT ImportOffset;
    FGuid Guid;
    TArray<FGenerationInfo> Generations;
};
extern INT GImportCount;

// An imported object: 0x18 bytes.
struct FObjectImport {
    FName ClassPackage;
    FName ClassName;
    short PackageIndex;
    short SourceIndex;
    FName ObjectName;
    UObject *XObject;
    class ULinkerLoad *SourceLinker;

    FObjectImport(UObject *InObject)
        : ClassPackage(InObject->GetClass()->GetOuter()->GetFName()),
          ClassName(InObject->GetClass()->GetFName()), PackageIndex(0), SourceIndex(-1),
          ObjectName(InObject->GetFName()), XObject(InObject), SourceLinker(0)
    {
        GImportCount++;
    }
};

// An exported object: 0x1c bytes.
struct FObjectExport {
    short ClassIndex;
    short SuperIndex;
    short PackageIndex;
    short HashNext;
    FName ObjectName;
    DWORD ObjectFlags;
    INT SerialOffset;
    UObject *Object;
    INT SerialSize;

    FObjectExport(UObject *InObject)
        : ClassIndex(0), SuperIndex(0), PackageIndex(0),
          ObjectName(InObject ? InObject->GetFName() : FName(NAME_None)),
          ObjectFlags(InObject ? InObject->GetFlags() & RF_Load : 0), SerialOffset(0),
          Object(InObject), SerialSize(0)
    {
    }
};

FArchive &operator<<(FArchive &Ar, FPackageFileSummary &Summary);
FArchive &operator<<(FArchive &Ar, FObjectImport &Import);
FArchive &operator<<(FArchive &Ar, FObjectExport &Export);
FArchive &operator<<(FArchive &Ar, FNameEntry &Entry);

class ULinker : public UObject {
public:
    UObject *LinkerRoot;
    FPackageFileSummary Summary;
    TArray<FName> NameMap;
    TArray<FObjectImport> ImportMap;
    TArray<FObjectExport> ExportMap;
    INT Success;
    TArray<TCHAR> Filename;
    DWORD ContextFlags;

    FString GetEntryPath(INT Index, const TCHAR *FakeRoot);
};

class ULinkerLoad : public ULinker {
};

class ULinkerSave : public ULinker, public FArchive {
public:
    FArchive *Saver;
    TArray<INT> ObjectIndices;
    TArray<INT> NameIndices;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ULinkerSave(UObject *InOuter, const TCHAR *InFilename, UBOOL bCompressed);
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0)
    {
        return StaticAllocateObject(StaticClass(), InOuter, InName, Flags, 0, GError, 0, 0);
    }
};
extern ULinkerSave *GTempSave;

INT __cdecl LinkerNameSort(const void *A, const void *B);
INT __cdecl LinkerImportSort(const void *A, const void *B);
INT __cdecl LinkerExportSort(const void *A, const void *B);

// Finds the objects that belong in the package.
class FArchiveSaveTagExports : public FArchive {
public:
    FArchiveSaveTagExports(UObject *InOuter) : Outer(InOuter) { ArIsSaving = ArIsPersistent = 1; }
    FArchive &operator<<(FName &Name);
    FArchive &operator<<(UObject *&Object);

    UObject *Outer;
};

// Finds the objects and names the package has to import.
class FArchiveSaveTagImports : public FArchive {
public:
    FArchiveSaveTagImports(ULinkerSave *InLinker, DWORD InContextFlags)
        : ContextFlags(InContextFlags), Linker(InLinker)
    {
        ArIsSaving = ArIsPersistent = 1;
    }
    FArchive &operator<<(FName &Name);
    FArchive &operator<<(UObject *&Object);

    DWORD ContextFlags;
    ULinkerSave *Linker;
};

// Finds the objects that refer to one object.
class FReferenceCountArchive : public FArchive {
public:
    FReferenceCountArchive(UObject *InTarget, UObject *Source);

    UObject *Target;
    INT Count;
};

inline void appQsort(void *Base, INT Num, INT Width,
                     INT (__cdecl *Compare)(const void *, const void *))
{
    qsort(Base, Num, Width, Compare);
}

#endif
