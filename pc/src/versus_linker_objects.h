// versus_linker_objects.h -- object system declarations for the package linker's own units
//
// Offsets and vtable slots come from the retail code at 0x57880-0x5a3c0. The
// names follow the retail strings, the known symbols of other units, or the role of each member.
#ifndef VERSUS_LINKER_OBJECTS_H
#define VERSUS_LINKER_OBJECTS_H

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef char ANSICHAR;
typedef short SWORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

enum { INDEX_NONE = -1 };

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *S);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src, unsigned int Count);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *S, const TCHAR *Find);
extern "C" __declspec(dllimport) TCHAR *__cdecl _wcsupr(TCHAR *S);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) int __cdecl _wcsnicmp(const TCHAR *A, const TCHAR *B, unsigned int N);
extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *S);

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline void *operator new(unsigned int, void *Mem) { return Mem; }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

void *appMemcpy(void *Dest, const void *Src, INT Count);

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    // The link passes this one's `this` on the stack.
    INT __stdcall AddZeroed(INT ElementSize, INT Count);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { FArray::Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((T *)Data)[i]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    INT AddItem(const T &Item);
    INT RemoveItem(const T &Item);
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    void Empty(INT Slack = 0) { FArray::Empty(sizeof(T), Slack); }
};

template<class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

template<class T> __declspec(noinline) INT TArray<T>::AddItem(const T &Item)
{
    INT Index = Add();
    (*this)(Index) = Item;
    return Index;
}

template<class T> __declspec(noinline) INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT i = 0; i < ArrayNum; i++)
        if ((*this)(i) == Item)
            Remove(i--);
    return OriginalNum - ArrayNum;
}

// The dynamic string; its members are recorded units of their own.
class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);
    FString &operator+=(const TCHAR *Str);
    FString operator+(const TCHAR *Str) const;
    FString operator+(const FString &Other) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    TCHAR operator()(INT i) const { return ((TCHAR *)Data)[i]; }
};

enum { NAME_SIZE = 64 };

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[NAME_SIZE];
};

extern TArray<FNameEntry *> FName_Names;

// NAME_MeshAlias is our name for the class name that stands in for "Mesh"; the names called
// Unk are known by their index alone.
enum EName {
    NAME_None = 0,
    NAME_Core = 0x14,
    NAME_Engine = 0x15,
    NAME_Camera = 0xa2,
    NAME_UnkA3 = 0xa3,
    NAME_Package = 0x2a2,
    NAME_Class = 0x2a5,
    NAME_Unk3BE = 0x3be,
    NAME_Unk3BF = 0x3bf,
    NAME_Material = 0x26879,
    NAME_MeshAlias = 0x2a9d8
};
enum EFindName { FNAME_Find, FNAME_Add, FNAME_Intrinsic };

class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);
    const TCHAR *operator*() const { return FName_Names(Index)->Name; }
    INT GetIndex() const { return Index; }
    void SetFlags(DWORD Flags) const { FName_Names(Index)->Flags |= Flags; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();
    void Logf(const TCHAR *Format, ...);
};
extern FOutputDevice *GError;
extern FOutputDevice *GNull;

// The device that shows progress to the user.
class FFeedbackContext : public FOutputDevice {
public:
    virtual UBOOL YesNof(const TCHAR *Format, ...);
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void StatusUpdatef(INT Numerator, INT Denominator, const TCHAR *Format, ...);
};
extern FFeedbackContext *GWarn;

struct FGuid {
    DWORD A, B, C, D;

    FGuid() {}
    FGuid(DWORD InA, DWORD InB, DWORD InC, DWORD InD) : A(InA), B(InB), C(InC), D(InD) {}

    friend UBOOL operator!=(const FGuid &X, const FGuid &Y)
    {
        return X.A != Y.A || X.B != Y.B || X.C != Y.C || X.D != Y.D;
    }
};

// The configuration files; slot 3 returns a string, or 0 when the key is missing.
class FConfigCache {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual const TCHAR *GetStr(const TCHAR *Section, INT unk_1, const TCHAR *Key, const TCHAR *Filename);
};
extern FConfigCache *GConfig;

class UObject;
class UClass;
class ULinkerLoad;
class UPackageMap;

// Object flags. Only those whose meaning the retail code shows are named.
enum EObjectFlags {
    RF_Unreachable = 0x00000002,
    RF_Public = 0x00000004,
    RF_TagExp = 0x00000010,
    RF_TagGarbage = 0x00000040,
    RF_Native = 0x04000000,
    RF_NeedLoad = 0x01000200,           // guess: two flags every new export carries
    RF_Load = 0x067f01a5,               // guess: the flags an export keeps from its package
    RF_Destroyed = 0x00800000,
    RF_Transient = 0x00004000,
    RF_LoadedName = 0x20000000,         // guess: a name that some loaded package uses
    RF_LoadForClient = 0x00010000,
    RF_LoadForServer = 0x00020000
};

const INT PACKAGE_FILE_TAG = 0x9e2a83c1;
const INT PACKAGE_FILE_VERSION = 0xaf;
const INT PACKAGE_MIN_VERSION = 60;
const DWORD PKG_BrokenLinks = 0x00000008;       // an import could not be resolved

// Object loading flags, named by the behaviour they select.
enum ELoadFlags {
    LOAD_NoWarn = 0x02,
    LOAD_Throw = 0x08,
    LOAD_Verify = 0x10,
    LOAD_AllowMissing = 0x20,
    LOAD_NoFile = 0x40,
    LOAD_NoVerify = 0x80,
    LOAD_Forgiving = 0x1000
};

// The interface under every object.
class FUnknown {
public:
    FUnknown() {}
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
};

class UObject : public FUnknown {
public:
    UObject() {}
    virtual ~UObject();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(class FArchive &Ar);
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    ULinkerLoad *Linker;
    INT LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UObject *GetOuter() const { return Outer; }
    UClass *GetClass() const { return Class; }
    FName GetFName() const { return Name; }
    const TCHAR *GetName() const { return *Name; }
    DWORD GetFlags() const { return ObjectFlags; }
    void SetFlags(DWORD NewFlags) { ObjectFlags |= NewFlags; }
    void ClearFlags(DWORD OldFlags) { ObjectFlags &= ~OldFlags; }
    ULinkerLoad *GetLinker() const { return Linker; }
    INT GetIndex() const { return Index; }
    // The copy of IsA that retail keeps out of line, at 0x4bc0. It also accepts a missing class.
    UBOOL IsA(UClass *SomeBase) const;
    // The link passes `this` in eax, the linker in esi and the index in edx.
    void SetLinker(ULinkerLoad *InLinker, INT InLinkerIndex);
    const TCHAR *GetPathName(UObject *StopOuter, TCHAR *Buffer) const;
    inline const TCHAR *GetFullName(TCHAR *Buffer = 0) const;

    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *Name,
                                     UBOOL ExactClass);
    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
                                     FName GroupName, FName ObjectName, UBOOL ExactClass);
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    static UObject *StaticConstructObject(UClass *InClass, UObject *InOuter, FName InName,
                                          DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                          UObject *SubobjectRoot);
    static UObject *CreatePackage(UObject *InOuter, const TCHAR *PackageName);
    static UObject *CreatePackage(UObject *InOuter, FName PackageName, FName GroupName, FName Name);
    static UBOOL ResolveName(UObject *&InPackage, const TCHAR *InName, TCHAR *OutName,
                             UBOOL Create, UBOOL Throw);
    static UBOOL ResolveName(UObject *&InPackage, FName PackageName, FName GroupName,
                             UBOOL Create, UBOOL Throw);
    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *InName,
                                     const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox);
    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
                                     FName GroupName, FName ObjectName, const TCHAR *Filename,
                                     DWORD LoadFlags, UPackageMap *Sandbox);
    static UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, const TCHAR *InName,
                                   const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox);
    static UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName,
                                   FName GroupName, FName ObjectName, const TCHAR *Filename,
                                   DWORD LoadFlags, UPackageMap *Sandbox);
    static ULinkerLoad *GetPackageLinker(UObject *InOuter, const TCHAR *InFilename, DWORD LoadFlags,
                                         UPackageMap *Sandbox, FGuid *CompatibleGuid,
                                         UBOOL *VersionMismatch, const TCHAR *Referencer);
    static void ResetLoaders(UObject *InOuter, UBOOL DynamicOnly, UBOOL ForceLazyLoad);
    static void BeginLoad();
    static void EndLoad();
    static void SerializeRootSet(class FArchive &Ar, DWORD KeepFlags, DWORD RequiredFlags);
    static void PurgeGarbage();
    static void SetLanguage(const TCHAR *LangExt);

    static TArray<UObject *> GObjObjects;
    static TArray<INT> GObjAvailable;
    static TArray<UObject *> GObjRoot;
    static TArray<ULinkerLoad *> GObjLoaders;
    static TArray<UObject *> GObjLoaded;
};

class UStruct;

class UField : public UObject {
public:
    virtual void Serialize(class FArchive &Ar);
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void Bind();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual UStruct *GetInheritanceSuper();

    UField *SuperField;
    UField *Next;
};

class UStruct : public UField {
public:
    UField *Children;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UClass : public UStruct {
public:
    BYTE unk_34[0x88 - 0x34];
    DWORD ClassFlags;
    BYTE unk_8c[0xa0 - 0x8c];
    TArray<UField *> NetFields;
    BYTE unk_ac[0x104 - 0xac];
    void (*ClassConstructor)(void *);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UClass *GetSuperClass() const { return (UClass *)SuperField; }

    // Whether this class is SomeBase or derives from it.
    UBOOL IsChildOf(const UClass *SomeBase) const
    {
        for (const UClass *TempClass = this; TempClass; TempClass = TempClass->GetSuperClass())
            if (TempClass == SomeBase)
                return 1;
        return 0;
    }
};

// Core.Package: 0x34 bytes.
class UPackage : public UObject {
public:
    BYTE unk_28[0x4];
    DWORD PackageFlags;
    void *DllHandle;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UPackage();
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags)
    {
        return StaticAllocateObject(StaticClass(), InOuter, InName, Flags, 0, GError, 0, 0);
    }
};

INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
void appThrowf(const TCHAR *Format, ...);
void SafeLoadError(DWORD LoadFlags, const TCHAR *Error, const TCHAR *Format, ...);

// The names' shared result buffer, and the literals the inlined copies of GetFullName share.
extern TCHAR PathResult[];
extern TCHAR FullNameClassFormat[];     // "%s "
extern TCHAR FullNameNone[];            // "None"

// The object's class name, a space and its path.
inline const TCHAR *UObject::GetFullName(TCHAR *Buffer) const
{
    TCHAR *Result = Buffer ? Buffer : PathResult;
    if (this) {
        appSprintf(Result, FullNameClassFormat, GetClass()->GetName());
        GetPathName(0, Result + wcslen(Result));
    } else
        wcscpy(Result, FullNameNone);
    return Result;
}

// The object as a T, or 0 when it is not one.
template<class T> inline T *Cast(UObject *Src)
{
    if (Src)
        for (UClass *TempClass = Src->GetClass(); TempClass; TempClass = TempClass->GetSuperClass())
            if (TempClass == T::StaticClass())
                return (T *)Src;
    return 0;
}

// UObject::StaticFindObject for the class T.
template<class T> inline T *FindObject(UObject *InOuter, FName PackageName, FName GroupName,
                                       FName ObjectName, UBOOL ExactClass = 0)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), InOuter, PackageName, GroupName,
                                          ObjectName, ExactClass);
}

template<class T> inline T *FindObject(UObject *InOuter, const TCHAR *Name, UBOOL ExactClass = 0)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), InOuter, Name, ExactClass);
}

// Walks every live object.
class FObjectIterator {
public:
    FObjectIterator();
    // Empty, and folded with other empty functions at 0x4a550.
    ~FObjectIterator();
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
    INT Index;
};


#endif // VERSUS_LINKER_OBJECTS_H
