// linker_objects.h -- object system declarations for the package linker's own units
//
// Offsets and vtable slots come from the retail code at 0x57880-0x5a3c0. The
// names follow the retail strings, the known symbols of other units, or the role of each member.
#ifndef VERSUS_OBJECT_LINKER_OBJECTS_H
#define VERSUS_OBJECT_LINKER_OBJECTS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/memory_allocator.h"
#include "../core/guid.h"
#include "../core/unknown.h"
#include "../core/config_cache.h"
#include "../core/name.h"
#include "../classes/object_globals.h"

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

#include "../core/name_table.h"
#include "../core/feedback_context.h"
#include "field.h"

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


class UClass;
class ULinkerLoad;
class UPackageMap;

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

class UStruct;

class UStruct : public UField {
public:
    virtual UStruct *GetInheritanceSuper();
UField *Children;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UClass : public UStruct {
public:
    virtual UStruct *GetInheritanceSuper();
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

// The object's class name, a space and its path.
inline const TCHAR *UObject::GetFullName(TCHAR *Buffer) const
{
    TCHAR *Result = Buffer ? Buffer : PathResult;
    if (this) {
        appSprintf(Result, L"%s ", GetClass()->GetName());
        GetPathName(0, Result + wcslen(Result));
    } else
        wcscpy(Result, L"None");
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
