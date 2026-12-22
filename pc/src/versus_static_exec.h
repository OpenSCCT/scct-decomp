// versus_static_exec.h -- what the object system's console commands work on
//
// Offsets come from the retail code at 0x188e0. Virtual functions are numbered where that code
// does not show what they do. Class names are the engine's where the binary, the scripts or a
// sibling build's symbols show them; the others are marked as invented.
#ifndef VERSUS_STATIC_EXEC_H
#define VERSUS_STATIC_EXEC_H

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef char ANSICHAR;

extern "C" {
unsigned int __cdecl strlen(const char *Text);
char *__cdecl strcpy(char *Dest, const char *Source);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count, unsigned int Size,
    int(__cdecl *Compare)(const void *, const void *));
}
#pragma intrinsic(strlen, strcpy)

enum EName { NAME_None = 0, NAME_ExecWarning = 568 };
enum EFindName { FNAME_Find, FNAME_Add, FNAME_Intrinsic };
enum { RF_Native = 0x4000000, RF_Marked = 0x8000000 };

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
    virtual void DumpAllocs() = 0;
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
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void *GetData() { return Data; }
    INT Num() const { return ArrayNum; }

protected:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    ~TArray();
    // FAKEMATCH: the original has as many inlined layers as this forwarder and GetObject add, but
    // the bytes do not show where. They only show in the operand order of LIST's class rows.
    INT Num() const { return FArray::Num(); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    INT AddItem(const T &Item);
};

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return static_cast<BYTE *>(Array.GetData()) + Index * Size;
}

class FString : public FArray {
public:
    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : L""; }
};

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[64];
};

class FName {
public:
    FName() {}
    FName(EName Name) : Index(Name) {}
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);
    const TCHAR *operator*() const { return Names(Index)->Name; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }

    static TArray<FNameEntry *> Names;

    INT Index;
};

class FOutputDevice {
public:
    void Log(const TCHAR *Text);
    void Logf(EName Event, const TCHAR *Format, ...);
    void Logf(const TCHAR *Format, ...);
};
extern FOutputDevice *GNull;

class UClass;
class UStruct;
class UProperty;
class FArchive;

class UObject {
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Serialize(FArchive &Ar);
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void PostEditChange();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();

    const TCHAR *GetName() const { return *Name; }
    UObject *GetOuter() const { return Outer; }
    UClass *GetClass() const { return Class; }
    DWORD GetFlags() const { return ObjectFlags; }
    void SetFlags(DWORD Flags) { ObjectFlags |= Flags; }
    UBOOL IsA(UClass *Base) const;
    UBOOL IsWithin(UObject *Container) const;
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;
    const TCHAR *GetFullName(TCHAR *Text = 0) const;

    static UBOOL StaticExec(const TCHAR *Cmd, FOutputDevice &Ar);
    static UObject *StaticFindObject(UClass *Type, UObject *InOuter, const TCHAR *Name,
        UBOOL bExactClass);
    static UObject *CreatePackage(UObject *InOuter, const TCHAR *Name);
    static void GlobalSetProperty(const TCHAR *Value, UClass *Type, UProperty *Property,
        INT Offset, UBOOL bImmediate);
    static void CollectGarbage(DWORD KeepFlags);
    static UBOOL ResolveName(UObject *&InPackage, const TCHAR *InName, TCHAR *OutName,
        UBOOL bCreate, UBOOL bThrow);
    static UObject *StaticConstructObject(UClass *Type, UObject *InOuter, FName Name,
        DWORD Flags);
    void __stdcall SaveConfig(DWORD Flags = 0x4000, const TCHAR *Filename = 0,
        UBOOL bUnknown = 1);

    static UObject *GObjHash[4096];
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT Index;
    UObject *HashNext;
    INT unk_0c[3];
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};
#define ANY_PACKAGE ((UObject *)-1)

class UPackage : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UField : public UObject {
public:
    virtual void Virtual25();
    virtual void Virtual26();

    UField *SuperField;
    UField *Next;
};

class UProperty : public UField {
public:
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual const TCHAR *ImportText(const TCHAR *Text, BYTE *Data, INT PortFlags);
    virtual UBOOL ExportText(INT Index, TCHAR *Text, BYTE *Data, BYTE *Delta, INT PortFlags);

    INT unk_30[3];
    INT Offset;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStruct : public UField {
public:
    virtual UStruct *GetInheritanceSuper();

    UField *Children;
    INT unk_34[13];
};

class UClass : public UStruct {
public:
    UBOOL IsChildOf(const UClass *Base) const
    {
        for (const UClass *Type = this; Type; Type = static_cast<UClass *>(Type->SuperField))
            if (Type == Base)
                return 1;
        return 0;
    }

    INT unk_68[17];
    TArray<BYTE> Defaults;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

struct FObjectImport {
    INT unk_00[6];
};
struct FObjectExport {
    INT unk_00[7];
};

// The part of a package's linker that the LINKERS command lists.
class ULinker : public UObject {
public:
    UObject *LinkerRoot;
    INT unk_2c[13];
    TArray<INT> Generations;
    TArray<FName> NameMap;
    TArray<FObjectImport> ImportMap;
    TArray<FObjectExport> ExportMap;
    INT unk_90;
    FString Filename;
    INT unk_a0[275];
    TArray<INT> LazyLoaders;
};

class FArchive {
public:
    FArchive()
        : ArVer(0xaf), ArNetVer(2000), ArLicenseeVer(0), ArIsLoading(0), ArIsSaving(0),
          ArIsTrans(0), ArIsPersistent(0), ArForEdit(1), ArForClient(1), ArForServer(1),
          ArIsError(0), ArIsCriticalError(0), ArContainsCode(3), unk_38(0),
          ArMaxSerializeSize(-1)
    {
    }
    virtual ~FArchive() {}
    virtual void Serialize(void *Data, INT Num) {}

    INT ArVer, ArNetVer, ArLicenseeVer;
    UBOOL ArIsLoading, ArIsSaving, ArIsTrans, ArIsPersistent;
    UBOOL ArForEdit, ArForClient, ArForServer;
    UBOOL ArIsError, ArIsCriticalError;
    INT ArContainsCode, unk_38, ArMaxSerializeSize;
};

// Counts the memory an object holds. Name invented.
class FObjectSizeArchive : public FArchive {
public:
    FObjectSizeArchive(UObject *Object);
    DWORD GetNum() const { return Num; }
    DWORD GetMax() const { return Max; }

protected:
    DWORD Num, Max;
};

// Counts how often an object refers to another. Name invented.
class FReferenceCountArchive : public FArchive {
public:
    FReferenceCountArchive(UObject *InTarget, UObject *Source);
    INT GetCount() const { return Count; }

protected:
    UObject *Target;
    INT Count;
};

// Prints what an object refers to outside of its package. Name invented.
class FDependencyArchive : public FArchive {
public:
    FDependencyArchive(FOutputDevice &InOutput, UObject *InPackage, UObject *InSource,
        TArray<UObject *> &InExcluded);

protected:
    INT unk_40;
    FOutputDevice &Output;
    UObject *Package;
    UObject *Source;
    TArray<UObject *> &Excluded;
};

// The memory held by one object. Name invented.
struct FObjectUsage {
    FObjectUsage(UObject *InObject, DWORD InNum, DWORD InMax)
        : Object(InObject), Num(InNum), Max(InMax)
    {
    }

    UObject *Object;
    DWORD Num, Max;
};

// The memory held by all of the objects of one class. Name invented.
struct FClassUsage {
    FClassUsage(UClass *InClass = 0) : Class(InClass), Count(0), Num(0), Max(0) {}
    void Add(const FObjectSizeArchive &Size)
    {
        Count++;
        Num += Size.GetNum();
        Max += Size.GetMax();
    }

    UClass *Class;
    INT Count;
    DWORD Num, Max;
};

class FFileManager {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual void Virtual2() = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, DWORD Unknown = 0) = 0;
};
extern FFileManager *GFileManager;

// Walks every object, stepping over the gaps that destroyed objects leave.
class FObjectIterator {
public:
    FObjectIterator();
    FObjectIterator &operator++();
    operator UBOOL() { return Index < Objects->Num(); }
    UObject *&operator*() { return GetObject(Index); }
    UObject *&operator->() { return **this; }

protected:
    // FAKEMATCH: the original's inlined layers, of unknown place; see TArray::Num
    UObject *&GetObject(INT InIndex) { return (*Objects)(InIndex); }

    TArray<UObject *> *Objects;
    INT Index;
};

// The object system's list of open package files. Name of the class invented.
class TObjectArrays {
public:
    static TArray<UObject *> Loaders;
};

extern DWORD GNoGarbageCollection_10c97144;     // name invented

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
ANSICHAR *appToAnsi(const TCHAR *Text, ANSICHAR *Buffer);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FName &Name);
UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL ParseToken(const TCHAR *&Stream, TCHAR *Result, INT MaxLen, UBOOL bUseEscape);
UBOOL ParseObject(const TCHAR *Stream, const TCHAR *Match, UClass *Type, UObject *&Object,
    UObject *InOuter);
template <class T>
inline UBOOL ParseObject(const TCHAR *Stream, const TCHAR *Match, T *&Object, UObject *InOuter)
{
    return ParseObject(Stream, Match, T::StaticClass(), (UObject *&)Object, InOuter);
}
template <class T> inline T *FindObject(UObject *InOuter, const TCHAR *Name)
{
    return static_cast<T *>(UObject::StaticFindObject(T::StaticClass(), InOuter, Name, 0));
}

UProperty *FindObjectProperty(UStruct *Struct, const TCHAR *Name);
TArray<UObject *> FindReferenceChain_18330(UObject *Object);
void LogNameHashStatistics(FOutputDevice &Ar);
void CountClassTree(UClass *Class, FOutputDevice &Ar, INT Indent, INT *ClassCount,
    bool bCountObjects, INT *ObjectCount, INT *ObjectBytes);

#endif
